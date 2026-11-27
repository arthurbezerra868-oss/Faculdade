
# Sistema de Gerenciamento de Senhas de Atendimento Clínico

## 1. Objetivo

Desenvolver um sistema em linguagem C para organizar o atendimento de pacientes em uma clínica médica, utilizando classificação de prioridades e gerenciamento de filas.

O sistema foi desenvolvido como atividade acadêmica da disciplina Algoritmos e Pensamento Computacional.

## 2. Funcionalidades

- Cadastro de pacientes.
- Identificação do gênero e idade.
- Registro das condições de prioridade.
- Classificação automática dos pacientes.
- Geração de senhas sequenciais.
- Gerenciamento de filas por prioridade.
- Chamada do próximo paciente.
- Finalização do atendimento.
- Painel de acompanhamento.
- Contagem de pacientes aguardando atendimento.

## 3. Regras de classificação

O sistema utiliza três categorias:

- Urgente (U): pacientes com idade superior a 80 anos.
- Preferencial (P): gestantes, lactantes, pessoas com necessidades especiais, pessoas com obesidade, mulheres com 60 anos ou mais e homens com 65 anos ou mais.
- Normal (N): pacientes que não se enquadram nas categorias anteriores.

A prioridade segue a ordem:

1. Urgente.
2. Preferencial.
3. Normal.

Dentro de cada categoria, é respeitada a ordem de cadastro (FIFO).

## 4. Tecnologias utilizadas

- Linguagem C.
- Biblioteca stdio.h.
- Biblioteca string.h.
- Estruturas (struct).
- Vetores.
- Funções.
- Estruturas condicionais.
- Estruturas de repetição.

## 5. Organização dos arquivos

- main.c: inicialização do programa.
- clinica.h: estruturas e protótipos.
- pacientes.c: cadastro e classificação.
- filas.c: gerenciamento das filas.
- painel.c: painel de atendimento.
- menu.c: interação com o usuário.

## 6. Como compilar

É necessário possuir um compilador GCC instalado.

No terminal, entre na pasta do projeto e execute:

```bash
gcc -std=c99 -Wall -Wextra main.c pacientes.c filas.c painel.c menu.c -o clinica
```

## 7. Como executar

No Windows:

```bash
clinica.exe
```

No Linux:

```bash
./clinica
```

## 8. Exemplo de utilização

Cadastro de paciente:

- Gênero: F
- Idade: 85
- Gestante: Não
- Lactante: Não
- Necessidade especial: Não
- Obesidade: Não

Resultado:

Senha gerada: U001
Categoria: Urgente

## 9. Funções implementadas

| Função | Responsabilidade |
|---|---|
| inicializarClinica() | Inicializar os dados |
| cadastrarPaciente() | Registrar pacientes |
| classificarPaciente() | Identificar prioridades |
| gerarSenha() | Gerar senhas |
| buscarProximoPaciente() | Localizar próximo atendimento |
| chamarProximoPaciente() | Realizar chamada |
| finalizarAtendimento() | Encerrar atendimento |
| contarPorCategoria() | Contabilizar pacientes |
| exibirPainel() | Mostrar painel |
| executarMenu() | Controlar as opções |

## 10. Considerações finais

O desenvolvimento permitiu aplicar conceitos fundamentais de programação estruturada, modularização, estruturas de dados e lógica computacional.

A separação das responsabilidades em funções e arquivos independentes facilita a manutenção, a compreensão e a expansão do sistema.
