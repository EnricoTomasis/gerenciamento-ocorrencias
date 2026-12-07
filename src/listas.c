#include "../include/listas.h"
#include "../include/utils.h"
#include "../include/consultas.h"
#include "../include/menus.h"


#include <stdlib.h>
#include <stdio.h>


void inicializar_lista_viaturas(controle_lista_viaturas_t *viaturas)
{
    viaturas->primeiro  = NULL;
    viaturas->ultimo    = NULL;
}


void inicializar_lista_ocorrencias(controle_lista_ocorrencias_t *ocorrencias)
{
    ocorrencias->primeiro   = NULL;
    ocorrencias->ultimo     = NULL;
}




viatura_t criar_nova_viatura(no_viatura_t *lista)
{
    viatura_t viatura;



    do {
        printf("Código..............: ");
        scanf("%hhu", &viatura.codigo);
        getchar();
    } while (verificar_viatura(lista, viatura.codigo) != NULL);

    printf("Tipo (1.Carro 2.Moto): ");
    scanf("%hhu", &viatura.tipo);
    getchar();


    printf("Fabricante..........: ");
    fgets(viatura.fabricante, T_STR, stdin);
    retirar_enter(viatura.fabricante);



   printf("Modelo..............: ");
    fgets(viatura.modelo, T_STR, stdin);
    retirar_enter(viatura.modelo);

    printf("Ano de fabricação...: ");
    scanf("%hu", &viatura.ano_fabricacao);

    printf("Valor de aquisição..: ");
    scanf("%f", &viatura.vlr_aquisicao);
    getchar();

    viatura.situacao = true; 


    return viatura;
}

ocorrencia_t criar_nova_ocorrencia(no_ocorrencia_t *lista)
{
    ocorrencia_t ocorrencia;

   

    do {
        printf("Código..............: ");
        scanf("%hhu", &ocorrencia.codigo);
        getchar();
    } while (verificar_ocorrencia(lista, ocorrencia.codigo) != NULL);

    ocorrencia.tipo = menu_tipo_ocorrencia();

    printf("Data (dd/mm/aaaa)...: ");
    scanf("%hhu/%hhu/%hu", &ocorrencia.data.dia, &ocorrencia.data.mes, &ocorrencia.data.ano);
    getchar();

    printf("Nome do solicitante.: ");
    fgets(ocorrencia.nome, T_STR, stdin);
    retirar_enter(ocorrencia.nome);

    ocorrencia.status = false;

    ocorrencia.codigo_viatura = 0;


    return ocorrencia;
}



no_viatura_t *criar_novo_no_viatura(viatura_t viatura)
{
    no_viatura_t *novo_no = NULL;

    novo_no = malloc(sizeof(no_viatura_t));


    novo_no->viatura    = viatura;
    novo_no->prox       = NULL;

    return novo_no;
}

no_ocorrencia_t *criar_novo_no_ocorrencia(ocorrencia_t ocorrencia)
{

    no_ocorrencia_t *novo_no = NULL;

    novo_no = malloc(sizeof(no_ocorrencia_t));

    novo_no->ocorrencia = ocorrencia;
    novo_no->prox       = NULL;


    return novo_no;
}



void inserir_no_lista_viatura(controle_lista_viaturas_t *controle, no_viatura_t *no_viatura)
{
    if (!controle->primeiro && !controle->ultimo) {
        controle->primeiro = controle->ultimo = no_viatura;
    }
    else {
        controle->ultimo->prox = no_viatura;
        controle->ultimo = no_viatura;
    }
}

void inserir_no_lista_ocorrencia(controle_lista_ocorrencias_t *controle, no_ocorrencia_t *no_ocorrencia)
{
    if (!controle->primeiro && !controle->ultimo) {
        controle->primeiro = controle->ultimo = no_ocorrencia;
    }
    else {
        controle->ultimo->prox = no_ocorrencia;
            controle->ultimo = no_ocorrencia;
    }
}




void remover_viatura(controle_lista_viaturas_t *controle, uint8_t codigo)
{

    no_viatura_t *atual = controle->primeiro;
    no_viatura_t *anterior = NULL;


    while (atual && atual->viatura.codigo != codigo) {
        anterior = atual;
        atual = atual->prox;
    }



    if (!atual) return;

    if (!anterior)
        controle->primeiro = atual->prox;
    else
        anterior->prox = atual->prox;


    if (atual == controle->ultimo)
        controle->ultimo = anterior;


    free(atual);
}

void remover_ocorrencia(controle_lista_ocorrencias_t *controle, uint8_t codigo)
{
    no_ocorrencia_t *atual = controle->primeiro;
    no_ocorrencia_t *anterior = NULL;

    while (atual && atual->ocorrencia.codigo != codigo) {
        anterior = atual;
        atual = atual->prox;
    }


    if (!atual) return;  



    if (!anterior)
        controle->primeiro = atual->prox;
    else
        anterior->prox = atual->prox;

    if (atual == controle->ultimo)
        controle->ultimo = anterior;


    free(atual);
}


void remover_ocorrencias_viatura(controle_lista_ocorrencias_t *controle, uint8_t codigo_viatura)
{
    no_ocorrencia_t *atual = controle->primeiro;
    no_ocorrencia_t *proximo = NULL;



    while (atual) {
        proximo = atual->prox;


        
        if (atual->ocorrencia.status == true && atual->ocorrencia.codigo_viatura == codigo_viatura)
            remover_ocorrencia(controle, atual->ocorrencia.codigo);

        atual = proximo;
    }
    


}