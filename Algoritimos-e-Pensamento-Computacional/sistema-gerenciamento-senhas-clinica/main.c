
#include "clinica.h"

int main() {

    Clinica clinica;

    // Inicializa os dados do sistema
    inicializarClinica(&clinica);

    // Inicia o menu principal
    executarMenu(&clinica);

    return 0;
}
