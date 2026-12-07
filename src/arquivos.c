#include "../include/arquivos.h"
#include "../include/conf.h"

#include "../include/listas.h"
#include "../include/utils.h"
#include "../include/relatorios.h"



#include <stdio.h>
#include <stdlib.h>



void salvar_dados_viaturas(no_viatura_t *viatura)
{
    FILE *fp = NULL;


    fp = fopen(ARQ_VIATURAS, "wb");


    if (!fp) return;


    while (viatura) {
        fwrite(&viatura->viatura, sizeof(viatura_t), 1, fp);
        viatura = viatura->prox;
    }


    fclose(fp);


}



void salvar_dados_ocorrencias(no_ocorrencia_t *ocorrencia)
{
   
    FILE *fp = NULL;



    fp = fopen(ARQ_OCORRENCIAS, "wb");


    if (!fp) return;


    while (ocorrencia) {
        fwrite(&ocorrencia->ocorrencia, sizeof(ocorrencia_t), 1, fp);
        ocorrencia = ocorrencia->prox;
    }


    fclose(fp);
}



void ler_dados_viaturas(controle_lista_viaturas_t *controle)
{
    FILE *fp = NULL;



    fp = fopen(ARQ_VIATURAS, "rb");


    if (!fp) return;

    viatura_t nova_viatura;
    no_viatura_t *novo_no_viatura = NULL;

    

    while (!feof(fp)) {
        fread(&nova_viatura, sizeof(viatura_t), 1, fp);
        if (!feof(fp)) {
            novo_no_viatura = criar_novo_no_viatura(nova_viatura);
            inserir_no_lista_viatura(controle, novo_no_viatura);
        }
    }


    fclose(fp);
}

void ler_dados_ocorrencias(controle_lista_ocorrencias_t *controle)
{

    FILE *fp = NULL;

    fp = fopen(ARQ_OCORRENCIAS, "rb");

    if (!fp) return;


    ocorrencia_t nova_ocorrencia;

    no_ocorrencia_t *novo_no_ocorrencia = NULL;

    

    while (!feof(fp)) {
        fread(&nova_ocorrencia, sizeof(ocorrencia_t), 1, fp);
        if (!feof(fp)) {
              novo_no_ocorrencia = criar_novo_no_ocorrencia(nova_ocorrencia);
            inserir_no_lista_ocorrencia(controle, novo_no_ocorrencia);
        }
    }


    fclose(fp);
}

void exportar_dados_viaturas_html(no_viatura_t *lista)
{

    FILE *fp = NULL;


    fp = fopen(VIATURAS_HTML, "w");

    
    if (!fp) return;

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>Código</th>");
    fprintf(fp, "<th>Tipo</th>");
    fprintf(fp, "<th>Fabricante</th>");
    fprintf(fp, "<th>Modelo</th>");
    fprintf(fp, "<th>Ano</th>");
    fprintf(fp, "<th>Valor de aquisição</th>");
    fprintf(fp, "<th>Situação</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while (lista) {

        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%hhu</td>", lista->viatura.codigo);
        fprintf(fp, "<td>%s</td>", mostrar_tipo_viatura(lista->viatura.tipo));
         fprintf(fp, "<td>%s</td>", lista->viatura.fabricante);
        fprintf(fp, "<td>%s</td>", lista->viatura.modelo);
        fprintf(fp, "<td>%hu</td>", lista->viatura.ano_fabricacao);
        fprintf(fp, "<td>%.2f</td>", lista->viatura.vlr_aquisicao);
        fprintf(fp, "<td>%s</td>", mostrar_situacao(lista->viatura));

        fprintf(fp, "</tr>\n");

        lista = lista->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);

}

void exportar_dados_ocorrencias_html(no_ocorrencia_t *lista)
{
    FILE *fp = NULL;


    fp = fopen(OCORRENCIAS_HTML, "w");

    if (!fp) return;

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>Código</th>");
    fprintf(fp, "<th>Tipo</th>");
    fprintf(fp, "<th>Data</th>");
    fprintf(fp, "<th>Nome</th>");
    fprintf(fp, "<th>Status</th>");
    fprintf(fp, "<th>Viatura</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");


    fprintf(fp, "<tbody>\n");

    while (lista) {

        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%hhu</td>", lista->ocorrencia.codigo);
        fprintf(fp, "<td>%s</td>", mostrar_tipo_ocorrencia(lista->ocorrencia.tipo));
        fprintf(fp, "<td>%02hhu/%02hhu/%04hu</td>", lista->ocorrencia.data.dia, lista->ocorrencia.data.mes, lista->ocorrencia.data.ano);
        fprintf(fp, "<td>%s</td>", lista->ocorrencia.nome);
        fprintf(fp, "<td>%s</td>", mostrar_status(lista->ocorrencia));
        fprintf(fp, "<td>%hhu</td>", lista->ocorrencia.codigo_viatura);

        fprintf(fp, "</tr>\n");

        lista = lista->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");


    fclose(fp);

}


void exportar_dados_viaturas_csv(no_viatura_t *lista)
{
    FILE *fp = NULL;



    fp = fopen(VIATURAS_CSV, "w");

    if (!fp) return;



    listar_viaturas(lista, fp, SAIDA_CSV);


    fclose(fp);

}

void exportar_dados_ocorrencias_csv(no_ocorrencia_t *lista)
{

    FILE *fp = NULL;

    fp = fopen(OCORRENCIAS_CSV, "w");


    if (!fp) return;

    listar_ocorrencias(lista, fp, SAIDA_CSV);

    fclose(fp);

}

void exportar_dados_viaturas_txt(no_viatura_t *lista)
{
    FILE *fp = NULL;


    fp = fopen(VIATURAS_TXT, "w");


    if (!fp) return;



    listar_viaturas(lista, fp, SAIDA_TXT);

    fclose(fp);
}

void exportar_dados_ocorrencias_txt(no_ocorrencia_t *lista)
{
    FILE *fp = NULL;


    fp = fopen(OCORRENCIAS_TXT, "w");


    if (!fp) return;


    listar_ocorrencias(lista, fp, SAIDA_TXT);

    fclose(fp);
    
}