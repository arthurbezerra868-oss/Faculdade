
#include <stdio.h>
#include "clinica.h"

int classificarPaciente(Paciente paciente) {

    // Categoria urgente: idade superior a 80 anos
    if (paciente.idade > 80) {
        return 2;
    }

    // Categoria preferencial
    if (
        paciente.gestante ||
        paciente.lactante ||
        paciente.necessidadeEspecial ||
        paciente.obesidade ||
        (paciente.genero == 'F' && paciente.idade >= 60) ||
        (paciente.genero == 'M' && paciente.idade >= 65)
    ) {
        return 1;
    }

    return 0;
}

void gerarSenha(Clinica *clinica, Paciente *paciente) {

    int categoria = classificarPaciente(*paciente);

    if (categoria == 2) {
        paciente->codigo = 'U';
        paciente->numero = clinica->proximaUrgente++;
        snprintf(paciente->categoria,
                 sizeof(paciente->categoria), "Urgente");

    } else if (categoria == 1) {
        paciente->codigo = 'P';
        paciente->numero = clinica->proximaPreferencial++;
        snprintf(paciente->categoria,
                 sizeof(paciente->categoria), "Preferencial");

    } else {
        paciente->codigo = 'N';
        paciente->numero = clinica->proximaNormal++;
        snprintf(paciente->categoria,
                 sizeof(paciente->categoria), "Normal");
    }
}

void cadastrarPaciente(Clinica *clinica) {

    Paciente novo = {0};

    if (clinica->total >= MAX_PACIENTES) {
        printf("\nLimite de pacientes atingido!\n");
        return;
    }

    printf("\n===== CADASTRO DE PACIENTE =====\n");

    printf("Genero (M/F): ");
    scanf(" %c", &novo.genero);

    if (novo.genero != 'M' && novo.genero != 'm' &&
        novo.genero != 'F' && novo.genero != 'f') {
        printf("Genero invalido!\n");
        return;
    }

    if (novo.genero == 'm') novo.genero = 'M';
    if (novo.genero == 'f') novo.genero = 'F';

    printf("Idade: ");
    if (scanf("%d", &novo.idade) != 1 || novo.idade < 0) {
        printf("Idade invalida!\n");
        return;
    }

    if (novo.genero == 'F') {
        printf("Gestante? (1-Sim / 0-Nao): ");
        if (scanf("%d", &novo.gestante) != 1 ||
            (novo.gestante != 0 && novo.gestante != 1)) {
            printf("Opcao invalida!\n");
            return;
        }
    }

    printf("Lactante? (1-Sim / 0-Nao): ");
    if (scanf("%d", &novo.lactante) != 1 ||
        (novo.lactante != 0 && novo.lactante != 1)) {
        printf("Opcao invalida!\n");
        return;
    }

    printf("Possui necessidade especial? (1-Sim / 0-Nao): ");
    if (scanf("%d", &novo.necessidadeEspecial) != 1 ||
        (novo.necessidadeEspecial != 0 &&
         novo.necessidadeEspecial != 1)) {
        printf("Opcao invalida!\n");
        return;
    }

    printf("Possui condicao de obesidade? (1-Sim / 0-Nao): ");
    if (scanf("%d", &novo.obesidade) != 1 ||
        (novo.obesidade != 0 && novo.obesidade != 1)) {
        printf("Opcao invalida!\n");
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
