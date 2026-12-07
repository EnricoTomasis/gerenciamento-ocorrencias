#include "../include/menus.h"


#include <stdio.h>

int menu_principal()
{

    int opcao;


    printf("----------------------------------\n");
    printf("gerenciamento-ocorrencias (Versão 1.0)\n");
    printf("----------------------------------\n");
    printf("1.Frota\n");
    printf("2.Ocorrências\n");
    printf("3.Atendimento\n");
    printf("4.Exportar dados\n");
    printf("0.Sair do programa\n");
    printf("----------------------------------\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}


int menu_frota()
{
    int opcao;


    printf("Menu >>> FROTA\n");
    printf("--------------------------------\n");
    printf("1.Incluir nova viatura\n");
    printf("2.Listar todas as viaturas\n");
    printf("3.Listar viaturas ativas\n");
    printf("4.Listar viaturas por modelo\n");
    printf("5.Dar baixa em uma viatura\n");
    printf("6.Consultar viatura pelo código\n");
    printf("7.Excluir viatura\n");
    printf("0.Retornar ao menu principal\n");
    printf("--------------------------------\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();


    return opcao;
}

int menu_ocorrencias()
{
    int opcao;

    printf("Menu >>> OCORRÊNCIAS\n");
    printf("--------------------------------\n");
    printf("1.Incluir nova ocorrência\n");
    printf("2.Listar todas as ocorrências\n");
    printf("3.Listar ocorrências atendidas\n");
      printf("4.Listar ocorrências pendentes\n");
    printf("5.Consultar ocorrência por código\n");
    printf("6.Consultar ocorrência por tipo\n");
    printf("7.Excluir ocorrência\n");
    printf("0.Retornar ao menu principal\n");
    printf("--------------------------------\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int menu_atendimento()
{
    int opcao;

    printf("Menu >>> ATENDIMENTO\n");
    printf("--------------------------------\n");
    printf("1.Atender uma ocorrência pendente\n");
    printf("2.Listar ocorrências atendidas por viatura\n");
    printf("3.Listar ocorrências atendidas por tipo\n");
    printf("4.Listar ocorrências atendidas por intervalo de data\n");
    printf("0.Retornar ao menu principal\n");
    printf("--------------------------------\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();



    return opcao;
}

int menu_exportar()
{
    int opcao;

    printf("Menu >>> EXPORTAR DADOS\n");
    printf("--------------------------------\n");
    printf("1.Exportar para .html\n");
    printf("2.Exportar para .csv\n");
    printf("3.Exportar para .txt\n");
    printf("0.Retornar ao menu principal\n");
    printf("--------------------------------\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();


    return opcao;
}


int menu_saida()
{


    int opcao;

    printf("Menu >>> SAÍDA DO RELATÓRIO\n");
    printf("--------------------------------\n");
    printf("1.Na tela\n");
    printf("2.Em arquivo .csv\n");
    printf("3.Em arquivo .txt\n");
    printf("--------------------------------\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int menu_tipo_ocorrencia()
{
    int opcao;


    printf("Tipo de ocorrência\n");
    printf("--------------------------------\n");
    printf("1.Assalto\n");
    printf("2.Latrocínio\n");
    printf("3.Roubo\n");
    printf("4.Furto\n");
    printf("5.Acidente de trânsito\n");
    printf("6.Outros\n");
    printf("--------------------------------\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();

    
    return opcao;
}