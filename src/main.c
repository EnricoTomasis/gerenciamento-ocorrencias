#include "../include/menus.h"
#include "../include/listas.h"
#include "../include/utils.h"
#include "../include/arquivos.h"
#include "../include/relatorios.h"
#include "../include/consultas.h"
#include "../include/conf.h"



#include <stdio.h>

int main()
{
    controle_lista_viaturas_t lista_viaturas;
    controle_lista_ocorrencias_t lista_ocorrencias;

    

    inicializar_lista_viaturas(&lista_viaturas);
    inicializar_lista_ocorrencias(&lista_ocorrencias);

  
    

    int opc_menu_principal, opc_menu_frota, opc_menu_ocorrencias,
        opc_menu_atendimento, opc_menu_exportar;

  
        

    FILE *fp = NULL;
    int saida;

    uint8_t codigo, codigo_viatura, tipo;
    string modelo;
    data_t data_inicial, data_final;
    no_viatura_t *viatura = NULL;
    no_ocorrencia_t *ocorrencia = NULL;

    limpar_tela();


 
    
    ler_dados_viaturas(&lista_viaturas);

    ler_dados_ocorrencias(&lista_ocorrencias);

    do {
        limpar_tela();
        opc_menu_principal = menu_principal();

        switch (opc_menu_principal) {
            case 1: do {
                        limpar_tela();
                        opc_menu_frota = menu_frota();

                        switch (opc_menu_frota) {
                            case 1: limpar_tela();
                                    inserir_no_lista_viatura(&lista_viaturas, criar_novo_no_viatura(criar_nova_viatura(lista_viaturas.primeiro)));
                                    break;

                            case 2: fp = escolher_saida(&saida);
                                    listar_viaturas(lista_viaturas.primeiro, fp, saida);
                                    fechar_saida(fp, saida);
                                    break;

                            case 3: fp = escolher_saida(&saida);
                                    listar_viaturas_ativas(lista_viaturas.primeiro, fp, saida);
                                    fechar_saida(fp, saida);
                                    break;

                            case 4: printf("Modelo da viatura? ");
                                    fgets(modelo, T_STR, stdin);
                                    retirar_enter(modelo);
                                    fp = escolher_saida(&saida);
                                    listar_viaturas_por_modelo(lista_viaturas.primeiro, modelo, fp, saida);
                                    fechar_saida(fp, saida);
                                    break;


                            case 5: printf("Código da viatura? ");
                                    scanf("%hhu", &codigo);
                                    getchar();
                                    viatura = verificar_viatura(lista_viaturas.primeiro, codigo);
                                    if (viatura) {
                                        viatura->viatura.situacao = false; 
                                        mostrar_mensagem("Baixa realizada. Pressione ENTER para continuar");
                                    }
                                    else {
                                        mostrar_mensagem("Viatura não encontrada. Pressione ENTER para continuar");
                                    }
                                    break;

                            case 6: printf("Código da viatura? ");
                                    scanf("%hhu", &codigo);
                                    getchar();
                                    #if LOCALIZAR_RECURSIVA == ON
                                    viatura = localizar_viatura_recursiva(lista_viaturas.primeiro, codigo);
                                    #else
                                    viatura = verificar_viatura(lista_viaturas.primeiro, codigo);
                                    #endif
                                    if (!viatura) {
                                        mostrar_mensagem("Viatura não encontrada. Pressione ENTER para continuar");
                                        break;
                                    }
                                    fp = escolher_saida(&saida);
                                    mostrar_cabecalho_viatura(fp, saida);
                                    mostrar_dados_viatura(viatura->viatura, fp, saida);
                                    fechar_saida(fp, saida);
                                    break;

                            case 7: printf("Código da viatura? ");
                                    scanf("%hhu", &codigo);
                                    getchar();
                                    if (verificar_viatura(lista_viaturas.primeiro, codigo)) {
                            
                                        remover_ocorrencias_viatura(&lista_ocorrencias, codigo);
                                        remover_viatura(&lista_viaturas, codigo);
                                        mostrar_mensagem("Viatura excluída. Pressione ENTER para continuar");
                                    }
                                    else {
                                        mostrar_mensagem("Viatura não encontrada. Pressione ENTER para continuar");
                                    }
                                    break;
                        }

                    } while (opc_menu_frota != 0);
                    break;

            case 2: do {
                        limpar_tela();
                        opc_menu_ocorrencias = menu_ocorrencias();



                        switch (opc_menu_ocorrencias) {
                            case 1: limpar_tela();
                                    inserir_no_lista_ocorrencia(&lista_ocorrencias, criar_novo_no_ocorrencia(criar_nova_ocorrencia(lista_ocorrencias.primeiro)));
                                    break;

                            case 2: fp = escolher_saida(&saida);
                                    listar_ocorrencias(lista_ocorrencias.primeiro, fp, saida);
                                    fechar_saida(fp, saida);
                                    break;

                            case 3: fp = escolher_saida(&saida);
                                    listar_ocorrencias_atendidas(lista_ocorrencias.primeiro, fp, saida);
                                    fechar_saida(fp, saida);
                                break;

                            case 4: fp = escolher_saida(&saida);
                                    listar_ocorrencias_pendentes(lista_ocorrencias.primeiro, fp, saida);
                                    fechar_saida(fp, saida);
                                    break;


                            case 5: printf("Código da ocorrência? ");
                                    scanf("%hhu", &codigo);
                                    getchar();
                                    ocorrencia = verificar_ocorrencia(lista_ocorrencias.primeiro, codigo);
                                    if (!ocorrencia) {
                                        mostrar_mensagem("Ocorrência não encontrada. Pressione ENTER para continuar");
                                        break;
                                    }
                                    fp = escolher_saida(&saida);
                                    mostrar_cabecalho_ocorrencia(fp, saida);
                                    mostrar_dados_ocorrencia(ocorrencia->ocorrencia, fp, saida);
                                    fechar_saida(fp, saida);
                                    break;


                            case 6: limpar_tela();
                                    tipo = menu_tipo_ocorrencia();
                                    fp = escolher_saida(&saida);
                                    listar_ocorrencias_por_tipo(lista_ocorrencias.primeiro, tipo, fp, saida);
                                    fechar_saida(fp, saida);
                                    break;

                            case 7: printf("Código da ocorrência? ");
                                    scanf("%hhu", &codigo);
                                    getchar();
                                    if (verificar_ocorrencia(lista_ocorrencias.primeiro, codigo)) {
                                        remover_ocorrencia(&lista_ocorrencias, codigo);
                                        mostrar_mensagem("Ocorrência excluída. Pressione ENTER para continuar");
                                    }
                                    else {
                                        mostrar_mensagem("Ocorrência não encontrada. Pressione ENTER para continuar");
                                    }
                                    break;
                        }

                    } while (opc_menu_ocorrencias != 0);
                    break;

            case 3: do {
                        limpar_tela();
                        opc_menu_atendimento = menu_atendimento();

                        switch (opc_menu_atendimento) {
                            case 1: printf("Código da ocorrência? ");
                                    scanf("%hhu", &codigo);
                                    getchar();
                                    ocorrencia = verificar_ocorrencia(lista_ocorrencias.primeiro, codigo);
                                    if (!ocorrencia) {
                                        mostrar_mensagem("Ocorrência não encontrada. Pressione ENTER para continuar");
                                        break;
                                    }
                                    if (ocorrencia->ocorrencia.status == true) {
                                        mostrar_mensagem("Somente ocorrências pendentes podem ser atendidas. Pressione ENTER para continuar");
                                        break;
                                    }

                                    printf("Código da viatura? ");
                                    scanf("%hhu", &codigo_viatura);
                                    getchar();
                                    viatura = verificar_viatura(lista_viaturas.primeiro, codigo_viatura);
                                    if (!viatura) {
                                        mostrar_mensagem("Viatura não encontrada. Pressione ENTER para continuar");
                                        break;
                                    }
                                    if (viatura->viatura.situacao == false) {
                                        mostrar_mensagem("Somente viaturas ativas podem ser utilizadas. Pressione ENTER para continuar");
                                        break;
                                    }

                                    ocorrencia->ocorrencia.codigo_viatura = codigo_viatura;
                                    ocorrencia->ocorrencia.status = true;  
                                    
                                    mostrar_mensagem("Ocorrência atendida. Pressione ENTER para continuar");
                                    break;

                            case 2: printf("Código da viatura? ");
                                    scanf("%hhu", &codigo_viatura);
                                    getchar();
                                    fp = escolher_saida(&saida);
                                    listar_atendidas_por_viatura(lista_ocorrencias.primeiro, codigo_viatura, fp, saida);
                                    fechar_saida(fp, saida);
                                    break;

                            case 3: limpar_tela();
                                    tipo = menu_tipo_ocorrencia();
                                    fp = escolher_saida(&saida);
                                    listar_atendidas_por_tipo(lista_ocorrencias.primeiro, tipo, fp, saida);
                                    fechar_saida(fp, saida);
                                    break;



                            case 4: printf("Data inicial (dd/mm/aaaa)? ");
                                    scanf("%hhu/%hhu/%hu", &data_inicial.dia, &data_inicial.mes, &data_inicial.ano);
                                    getchar();
                                    printf("Data final (dd/mm/aaaa)? ");
                                    scanf("%hhu/%hhu/%hu", &data_final.dia, &data_final.mes, &data_final.ano);
                                    getchar();
                                    fp = escolher_saida(&saida);
                                    listar_atendidas_por_data(lista_ocorrencias.primeiro, data_inicial, data_final, fp, saida);
                                    fechar_saida(fp, saida);
                                    break;
                        }

                    } while (opc_menu_atendimento != 0);
                    break;

            case 4: do {
                        limpar_tela();
                        opc_menu_exportar = menu_exportar();


                        switch (opc_menu_exportar) {
                            case 1: exportar_dados_viaturas_html(lista_viaturas.primeiro);
                                    exportar_dados_ocorrencias_html(lista_ocorrencias.primeiro);
                                    mostrar_mensagem("Arquivos .html gerados na pasta relatorios. Pressione ENTER para continuar");
                                    break;


                            case 2: exportar_dados_viaturas_csv(lista_viaturas.primeiro);
                                    exportar_dados_ocorrencias_csv(lista_ocorrencias.primeiro);
                                    mostrar_mensagem("Arquivos .csv gerados na pasta relatorios. Pressione ENTER para continuar");
                                    break;

                                    
                            case 3: exportar_dados_viaturas_txt(lista_viaturas.primeiro);
                                    exportar_dados_ocorrencias_txt(lista_ocorrencias.primeiro);
                                    mostrar_mensagem("Arquivos .txt gerados na pasta relatorios. Pressione ENTER para continuar");
                                    break;
                        }

                    } while (opc_menu_exportar != 0);
                    break;
        }

    } while (opc_menu_principal != 0);

    

    
    salvar_dados_viaturas(lista_viaturas.primeiro);
    salvar_dados_ocorrencias(lista_ocorrencias.primeiro);

    
    return 0;
}