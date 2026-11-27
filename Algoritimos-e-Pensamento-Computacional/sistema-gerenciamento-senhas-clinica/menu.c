
#include <stdio.h>
#include "clinica.h"

void executarMenu(Clinica *clinica) {

    int opcao;

    do {

        printf("\n================================\n");
        printf(" SISTEMA DE ATENDIMENTO CLINICO\n");
        printf("================================\n");

        printf("1 - Cadastrar paciente\n");
        printf("2 - Chamar proximo paciente\n");
        printf("3 - Finalizar atendimento\n");
        printf("4 - Exibir painel\n");
        printf("0 - Encerrar sistema\n");

        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {

            printf("\nEntrada invalida!\n");

            int caractere;
            while ((caractere = getchar()) != '\n' &&
                   caractere != EOF);

            opcao = -1;
            continue;
        }

        switch (opcao) {

            case 1:
                cadastrarPaciente(clinica);
                break;

            case 2:
                chamarProximoPaciente(clinica);
                break;

            case 3:
                finalizarAtendimento(clinica);
                break;

            case 4:
                exibirPainel(clinica);
                break;

            case 0:
                printf("\nSistema encerrado.\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);
}
