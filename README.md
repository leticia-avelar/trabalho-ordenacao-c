# Algoritmos de Ordenação em C

Projeto desenvolvido em C (`-std=c11`) para implementar, testar e analisar comparativamente os algoritmos **Bubble Sort**, **Selection Sort** e **Insertion Sort**, incluindo testes unitários automatizados, benchmark de tempo de execução, cobertura de código (`gcov`), profiling (`gprof`) e análise estática (`cppcheck`).

## Estrutura do Projeto

- `include/sort.h` — declarações das funções de ordenação e utilitários (`is_sorted`, `copy_array`).
- `src/` — implementação dos algoritmos e do programa principal:
  - `bubble_sort.c` — implementação do Bubble Sort (com parada antecipada quando não há trocas).
  - `selection_sort.c` — implementação do Selection Sort.
  - `insertion_sort.c` — implementação do Insertion Sort.
  - `utils.c` — funções auxiliares de verificação de ordenação e cópia de vetores.
  - `main.c` — programa de benchmark de tempo nos cenários aleatório, ordenado e inverso.
- `tests/test_sort.c` — suíte de testes unitários para todos os algoritmos e utilitários.
- `Makefile` — automação de compilação, execução, testes, análise estática e limpeza.

## Ambiente Utilizado

- **Sistema / Terminal:** Windows com **MSYS2 UCRT64** (estrutura e `Makefile` compatíveis também com ambientes Linux/Unix).
- **Compilador e Ferramentas:** `gcc` (padrão C11 com `-Wall -Wextra -Werror`), `make`, `gcov`, `gprof`, `cppcheck` e `git`.

## Como Compilar e Executar

No terminal **MSYS2 UCRT64**, dentro da pasta raiz do projeto:

### Executar os testes unitários
```bash
make clean && make test
