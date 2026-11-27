
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "clinica.h"

/* Leitura e validacao da opcao do menu */
static int lerOpcao(int *opcao) {

    char entrada[100];
    char *fim;
    long valor;

    printf("Escolha uma opcao: ");

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return 0;
    }

    valor = strtol(entrada, &fim, 10);

    while (isspace((unsigned char)*fim)) {
        fim++;
    }

    if (fim == entrada || *fim != '\0' ||
        valor < 0 || valor > 4) {
        return -1;
    }

    *opcao = (int)valor;

    return 1;
}

/* Exibicao e controle do menu principal */
void executarMenu(Clinica *clinica) {

    int opcao;
    int resultado;

    do {

        printf("\n");
        printf("====================================\n");
        printf("     SISTEMA DE ATENDIMENTO CLINICO\n");
        printf("====================================\n");

        printf("1 - Cadastrar paciente\n");
        printf("2 - Chamar proximo paciente\n");
        printf("3 - Finalizar atendimento\n");
        printf("4 - Exibir painel de atendimento\n");
        printf("0 - Encerrar sistema\n");

        printf("------------------------------------\n");

        resultado = lerOpcao(&opcao);

        if (resultado == 0) {
            printf("\nEntrada encerrada. Finalizando sistema.\n");
            return;
        }

        if (resultado == -1) {
            printf("\nOpcao invalida! Digite um numero de 0 a 4.\n");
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
                printf("\nSistema encerrado com sucesso!\n");
                break;

            default:
                printf("\nOpcao nao reconhecida.\n");
                break;
        }

    } while (opcao != 0);
}
