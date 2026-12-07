#include "../include/consultas.h"
#include <string.h>

no_viatura_t *verificar_viatura(no_viatura_t *lista, uint8_t codigo)
{
    while (lista) {
        if (lista->viatura.codigo == codigo) return lista;
        lista = lista->prox;
    }

    return NULL;

}


no_viatura_t *localizar_viatura_recursiva(no_viatura_t *lista, uint8_t codigo)
{

    if(lista == NULL) return NULL;

    if (lista->viatura.codigo == codigo) return lista;

    return localizar_viatura_recursiva(lista->prox, codigo);
}

no_ocorrencia_t *verificar_ocorrencia(no_ocorrencia_t *lista, uint8_t codigo)
{
    while (lista) {
        if (lista->ocorrencia.codigo == codigo) return lista;
          lista = lista->prox;
    }

    
    return NULL;
}