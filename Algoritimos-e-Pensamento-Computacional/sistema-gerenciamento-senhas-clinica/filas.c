
#include <stdio.h>
#include "clinica.h"

void inicializarClinica(Clinica *clinica) {

    clinica->total = 0;

    clinica->proximaNormal = 1;
    clinica->proximaPreferencial = 1;
    clinica->proximaUrgente = 1;

    clinica->atual = -1;
}

int buscarProximoPaciente(Clinica *clinica) {

    int categoria;
    int i;

    // Percorre as categorias por ordem de prioridade
    for (categoria = 2; categoria >= 0; categoria--) {

        for (i = 0; i < clinica->total; i++) {

            if (!clinica->pacientes[i].atendido &&
                i != clinica->atual &&
                classificarPaciente(clinica->pacientes[i]) == categoria) {

                return i;
            }
        }
    }

    return -1;
}

void chamarProximoPaciente(Clinica *clinica) {

    if (clinica->atual != -1) {
        printf("\nFinalize o atendimento atual antes de chamar outro.\n");
        return;
    }

    int indice = buscarProximoPaciente(clinica);

    if (indice == -1) {
        printf("\nNao existem pacientes aguardando atendimento.\n");
        return;
    }

    clinica->atual = indice;

    Paciente paciente = clinica->pacientes[indice];

    printf("\n========== CHAMADA ==========\n");
    printf("Senha: %c%03d\n",
           paciente.codigo, paciente.numero);
    printf("Categoria: %s\n", paciente.categoria);
    printf("=============================\n");
}

void finalizarAtendimento(Clinica *clinica) {

    if (clinica->atual == -1) {
        printf("\nNao existe atendimento em andamento.\n");
        return;
    }

    clinica->pacientes[clinica->atual].atendido = 1;

    printf("\nAtendimento da senha %c%03d finalizado!\n",
           clinica->pacientes[clinica->atual].codigo,
           clinica->pacientes[clinica->atual].numero);

    clinica->atual = -1;
}

int contarPorCategoria(Clinica *clinica, int categoria) {

    int i;
    int quantidade = 0;

    for (i = 0; i < clinica->total; i++) {

        if (!clinica->pacientes[i].atendido &&
            i != clinica->atual &&
            classificarPaciente(clinica->pacientes[i]) == categoria) {

            quantidade++;
        }
    }

    return quantidade;
}
