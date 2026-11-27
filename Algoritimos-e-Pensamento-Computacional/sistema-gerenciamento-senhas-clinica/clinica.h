
#ifndef CLINICA_H
#define CLINICA_H

#define MAX_PACIENTES 500

typedef struct {
    int numero;
    char codigo;
    char categoria[15];

    char genero;
    int idade;

    int gestante;
    int lactante;
    int necessidadeEspecial;
    int obesidade;

    int atendido;
} Paciente;

typedef struct {
    Paciente pacientes[MAX_PACIENTES];
    int total;

    int proximaNormal;
    int proximaPreferencial;
    int proximaUrgente;

    int atual;
} Clinica;

/* Inicialização */
void inicializarClinica(Clinica *clinica);

/* Cadastro */
void cadastrarPaciente(Clinica *clinica);
int classificarPaciente(Paciente paciente);
void gerarSenha(Clinica *clinica, Paciente *paciente);

/* Filas */
int buscarProximoPaciente(Clinica *clinica);
void chamarProximoPaciente(Clinica *clinica);
void finalizarAtendimento(Clinica *clinica);
int contarPorCategoria(Clinica *clinica, int categoria);

/* Painel */
void exibirPainel(Clinica *clinica);

/* Menu */
void executarMenu(Clinica *clinica);

#endif
