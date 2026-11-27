
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "clinica.h"

static int lerInteiro(const char *mensagem, int minimo,
                      int maximo, int *valor) {
    char entrada[100];
    char *fim;
    long numero;

    while (1) {
        printf("%s", mensagem);

        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            return 0;
        }

        numero = strtol(entrada, &fim, 10);

        while (isspace((unsigned char)*fim)) {
            fim++;
        }

        if (fim == entrada || *fim != '\0' ||
            numero < minimo || numero > maximo) {
            printf("Valor invalido! Tente novamente.\n");
            continue;
        }

        *valor = (int)numero;
        return 1;
    }
}

static int lerGenero(char *genero) {
    char entrada[100];
    char letra;
    char extra;

    while (1) {
        printf("Genero (M/F): ");

        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            return 0;
        }

        if (sscanf(entrada, " %c %c", &letra, &extra) != 1) {
            printf("Digite somente M ou F.\n");
            continue;
        }

        letra = (char)toupper((unsigned char)letra);

        if (letra != 'M' && letra != 'F') {
            printf("Genero invalido!\n");
            continue;
        }

        *genero = letra;
        return 1;
    }
}

int classificarPaciente(Paciente paciente) {

    if (paciente.idade > 80) {
        return 2;
    }

    if (paciente.gestante ||
        paciente.lactante ||
        paciente.necessidadeEspecial ||
        paciente.obesidade ||
        (paciente.genero == 'F' && paciente.idade >= 60) ||
        (paciente.genero == 'M' && paciente.idade >= 65)) {
        return 1;
    }

    return 0;
}

void gerarSenha(Clinica *clinica, Paciente *paciente) {

    int categoria = classificarPaciente(*paciente);

    if (categoria == 2) {
        paciente->codigo = 'U';
        paciente->numero = clinica->proximaUrgente++;
        strcpy(paciente->categoria, "Urgente");

    } else if (categoria == 1) {
        paciente->codigo = 'P';
        paciente->numero = clinica->proximaPreferencial++;
        strcpy(paciente->categoria, "Preferencial");

    } else {
        paciente->codigo = 'N';
        paciente->numero = clinica->proximaNormal++;
        strcpy(paciente->categoria, "Normal");
    }
}

void cadastrarPaciente(Clinica *clinica) {

    Paciente novo = {0};
    int resposta;

    if (clinica->total >= MAX_PACIENTES) {
        printf("\nLimite de pacientes atingido!\n");
        return;
    }

    printf("\n===== CADASTRO DE PACIENTE =====\n");

    if (!lerGenero(&novo.genero)) {
        printf("Cadastro cancelado.\n");
        return;
    }

    if (!lerInteiro("Idade: ", 0, 130, &novo.idade)) {
        printf("Cadastro cancelado.\n");
        return;
    }

    if (novo.genero == 'F') {
        if (!lerInteiro("Gestante? (1-Sim / 0-Nao): ",
                        0, 1, &novo.gestante)) {
            printf("Cadastro cancelado.\n");
            return;
        }
    }

    if (!lerInteiro("Lactante? (1-Sim / 0-Nao): ",
                    0, 1, &novo.lactante)) {
        printf("Cadastro cancelado.\n");
        return;
    }

    if (!lerInteiro("Possui necessidade especial? (1-Sim / 0-Nao): ",
                    0, 1, &novo.necessidadeEspecial)) {
        printf("Cadastro cancelado.\n");
        return;
    }

    if (!lerInteiro("Possui condicao de obesidade? (1-Sim / 0-Nao): ",
                    0, 1, &novo.obesidade)) {
        printf("Cadastro cancelado.\n");
        return;
    }

    gerarSenha(clinica, &novo);

    novo.atendido = 0;

    clinica->pacientes[clinica->total] = novo;
    clinica->total++;

    printf("\nPaciente cadastrado com sucesso!\n");
    printf("Senha gerada: %c%03d\n",
           novo.codigo, novo.numero);
    printf("Categoria: %s\n", novo.categoria);
}
