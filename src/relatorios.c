#include "../include/relatorios.h"
#include "../include/utils.h"
#include "../include/menus.h"
#include "../include/conf.h"


#include <string.h>



FILE *escolher_saida(int *saida)
{
    FILE *fp = NULL;
    string nome_arquivo;
    char caminho[T_STR + 20];

    limpar_tela();
    *saida = menu_saida();



    
    if (*saida != SAIDA_CSV && *saida != SAIDA_TXT) {
        *saida = SAIDA_TELA;
        limpar_tela();
        return stdout;
    }

    printf("Nome do arquivo (sem extensão): ");
    fgets(nome_arquivo, T_STR, stdin);
    retirar_enter(nome_arquivo);

    if (*saida == SAIDA_CSV)
        sprintf(caminho, "%s%s.csv", PASTA_RELATORIOS, nome_arquivo);
    else
        sprintf(caminho, "%s%s.txt", PASTA_RELATORIOS, nome_arquivo);

    fp = fopen(caminho, "w");


    
    if (!fp) {
        *saida = SAIDA_TELA;
        return stdout;
    }

    return fp;
}

void fechar_saida(FILE *fp, int saida)
{
    if (saida != SAIDA_TELA) fclose(fp);

    mostrar_mensagem("Pressione ENTER para continuar");
}





void mostrar_cabecalho_viatura(FILE *fp, int saida)
{
    if (saida == SAIDA_CSV)
        fprintf(fp, "Código; Tipo; Fabricante; Modelo; Ano; Valor de aquisição; Situação\n");
}

void mostrar_cabecalho_ocorrencia(FILE *fp, int saida)
{
    if (saida == SAIDA_CSV)
        fprintf(fp, "Código; Tipo; Data; Nome; Status; Viatura\n");
}

void mostrar_dados_viatura(viatura_t viatura, FILE *fp, int saida)

{

    if (saida == SAIDA_CSV) {
        fprintf(fp, "%hhu;", viatura.codigo);
        fprintf(fp, "%s;", mostrar_tipo_viatura(viatura.tipo));
        fprintf(fp, "%s;", viatura.fabricante);
        fprintf(fp, "%s;", viatura.modelo);
        fprintf(fp, "%hu;", viatura.ano_fabricacao);
        fprintf(fp, "%.2f;", viatura.vlr_aquisicao);
        fprintf(fp, "%s\n", mostrar_situacao(viatura));
        return;
    }


    
    fprintf(fp, "Código..............: %hhu\n", viatura.codigo);
    fprintf(fp, "Tipo................: %s\n", mostrar_tipo_viatura(viatura.tipo));
    fprintf(fp, "Fabricante..........: %s\n", viatura.fabricante);
    fprintf(fp, "Modelo..............: %s\n", viatura.modelo);
    fprintf(fp, "Ano de fabricação...: %hu\n", viatura.ano_fabricacao);
    fprintf(fp, "Valor de aquisição..: %.2f\n", viatura.vlr_aquisicao);
    fprintf(fp, "Situação............: %s\n\n", mostrar_situacao(viatura));
}



void mostrar_dados_ocorrencia(ocorrencia_t ocorrencia, FILE *fp, int saida)
{
    if (saida == SAIDA_CSV) {
        fprintf(fp, "%hhu;", ocorrencia.codigo);
        fprintf(fp, "%s;", mostrar_tipo_ocorrencia(ocorrencia.tipo));
        fprintf(fp, "%02hhu/%02hhu/%04hu;", ocorrencia.data.dia, ocorrencia.data.mes, ocorrencia.data.ano);
        fprintf(fp, "%s;", ocorrencia.nome);
        fprintf(fp, "%s;", mostrar_status(ocorrencia));
        fprintf(fp, "%hhu\n", ocorrencia.codigo_viatura);
        return;
    }




    fprintf(fp, "Código..............: %hhu\n", ocorrencia.codigo);
    fprintf(fp, "Tipo................: %s\n", mostrar_tipo_ocorrencia(ocorrencia.tipo));
    fprintf(fp, "Data................: %02hhu/%02hhu/%04hu\n", ocorrencia.data.dia, ocorrencia.data.mes, ocorrencia.data.ano);
    fprintf(fp, "Nome................: %s\n", ocorrencia.nome);
     fprintf(fp, "Status..............: %s\n", mostrar_status(ocorrencia));
    fprintf(fp, "Viatura.............: %hhu\n\n", ocorrencia.codigo_viatura);
}



void listar_viaturas(no_viatura_t *lista, FILE *fp, int saida)
{
    
    mostrar_cabecalho_viatura(fp, saida);


    while (lista) {
        mostrar_dados_viatura(lista->viatura, fp, saida);
        lista = lista->prox;
    }
}



void listar_viaturas_ativas(no_viatura_t *lista, FILE *fp, int saida)

{
    mostrar_cabecalho_viatura(fp, saida);



    while (lista) {
        if (lista->viatura.situacao == true) {
            mostrar_dados_viatura(lista->viatura, fp, saida);
        }
        lista = lista->prox;

    }
}

void listar_viaturas_por_modelo(no_viatura_t *lista, char *modelo, FILE *fp, int saida)

{
    mostrar_cabecalho_viatura(fp, saida);

    while (lista) {
        if (!strcmp(modelo, lista->viatura.modelo)) {
            mostrar_dados_viatura(lista->viatura, fp, saida);
        }
        lista = lista->prox;
    }
}




void listar_ocorrencias(no_ocorrencia_t *lista, FILE *fp, int saida)
{
    mostrar_cabecalho_ocorrencia(fp, saida);

    while (lista) {
        mostrar_dados_ocorrencia(lista->ocorrencia, fp, saida);
        lista = lista->prox;
    }
}

void listar_ocorrencias_atendidas(no_ocorrencia_t *lista, FILE *fp, int saida)
{
    mostrar_cabecalho_ocorrencia(fp, saida);

    while (lista) {
        if (lista->ocorrencia.status == true) {
            mostrar_dados_ocorrencia(lista->ocorrencia, fp, saida);
        }
        lista = lista->prox;
    }
}


void listar_ocorrencias_pendentes(no_ocorrencia_t *lista, FILE *fp, int saida)
{

    mostrar_cabecalho_ocorrencia(fp, saida);


    while (lista) {
        if (lista->ocorrencia.status == false) {
            mostrar_dados_ocorrencia(lista->ocorrencia, fp, saida);
        }
          lista = lista->prox;
    }
}



void listar_ocorrencias_por_tipo(no_ocorrencia_t *lista, uint8_t tipo, FILE *fp, int saida)
{
    mostrar_cabecalho_ocorrencia(fp, saida);

    while (lista) {
        if (lista->ocorrencia.tipo == tipo) {
            mostrar_dados_ocorrencia(lista->ocorrencia, fp, saida);
        }
        lista = lista->prox;
    }
}





void listar_atendidas_por_viatura(no_ocorrencia_t *lista, uint8_t codigo_viatura, FILE *fp, int saida)
{
    mostrar_cabecalho_ocorrencia(fp, saida);

    while (lista) {
        if (lista->ocorrencia.status == true && lista->ocorrencia.codigo_viatura == codigo_viatura) {
            mostrar_dados_ocorrencia(lista->ocorrencia, fp, saida);
        }
        lista = lista->prox;
    }
}


void listar_atendidas_por_tipo(no_ocorrencia_t *lista, uint8_t tipo, FILE *fp, int saida)
{

    mostrar_cabecalho_ocorrencia(fp, saida);


    while (lista) {
        if (lista->ocorrencia.status == true && lista->ocorrencia.tipo == tipo) {
            mostrar_dados_ocorrencia(lista->ocorrencia, fp, saida);
        }
        lista = lista->prox;
    }
}

void listar_atendidas_por_data(no_ocorrencia_t *lista, data_t inicio, data_t fim, FILE *fp, int saida)
{
    uint32_t data;



    mostrar_cabecalho_ocorrencia(fp, saida);


    while (lista) {
        data = data_para_numero(lista->ocorrencia.data);

        if (lista->ocorrencia.status == true &&
            data >= data_para_numero(inicio) && data <= data_para_numero(fim)) {
            mostrar_dados_ocorrencia(lista->ocorrencia, fp, saida);
        }
        lista = lista->prox;
    }

}