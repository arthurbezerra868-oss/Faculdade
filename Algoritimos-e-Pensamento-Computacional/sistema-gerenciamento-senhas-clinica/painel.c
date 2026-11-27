
#include <stdio.h>
#include "clinica.h"

void exibirPainel(Clinica *clinica) {

    int i;
    int categoria;

    printf("\n====================================\n");
    printf("       PAINEL DE ATENDIMENTO\n");
    printf("====================================\n");

    if (clinica->atual != -1) {

        Paciente atual = clinica->pacientes[clinica->atual];

        printf("EM ATENDIMENTO: %c%03d\n",
               atual.codigo, atual.numero);

        printf("Categoria: %s\n", atual.categoria);

    } else {
        printf("EM ATENDIMENTO: Nenhum paciente\n");
    }

    printf("\n----- PACIENTES AGUARDANDO -----\n");

    for (categoria = 2; categoria >= 0; categoria--) {

        for (i = 0; i < clinica->total; i++) {

            Paciente p = clinica->pacientes[i];

            if (!p.atendido &&
                i != clinica->atual &&
                classificarPaciente(p) == categoria) {

                printf("Senha: %c%03d | Categoria: %s\n",
                       p.codigo, p.numero, p.categoria);
            }
        }
    }

    printf("\n----- QUANTIDADE EM ESPERA -----\n");

    printf("Urgentes: %d\n",
           contarPorCategoria(clinica, 2));

    printf("Preferenciais: %d\n",
           contarPorCategoria(clinica, 1));

    printf("Normais: %d\n",
           contarPorCategoria(clinica, 0));

    printf("====================================\n");
}
