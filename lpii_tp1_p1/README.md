# Trabalho Prático 1 – LPII 2026.1

**Nome:** FELIPE BERNARDO MOREIRA

**Matrícula:** 20240037183

## Problema escolhido

Escolhi o problema P1 – Multiplicação de Matrizes Grandes.

O objetivo é calcular o produto C = A × B entre duas matrizes quadradas de dimensão n × n. A versão sequencial realiza todo o cálculo em uma única thread, enquanto a versão paralela divide as linhas da matriz resultado entre várias threads utilizando a biblioteca pthreads. Como cada thread escreve em regiões diferentes da matriz C, não há necessidade de sincronização durante a computação.

## Compilação

### GCC

```bash
gcc -O2 -Wall -Wextra -pthread src/*.c -o meu_exe
```

### CMake

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Execução

```bash
./meu_exe [tamanho_matriz] [threads] [execucoes]
```

Exemplo:

```bash
./meu_exe 1000 4 6
```

Onde:

* tamanho_matriz = dimensão da matriz n × n
* threads = número de threads utilizadas
* execucoes = quantidade de execuções para cálculo da média

## Ambiente de teste

* Sistema Operacional: Linux (Ubuntu 24.04)
* CPU: AMD A8 PRO-7600B R7, 10 Compute Cores 4C+6G
* Núcleos físicos: 2
* Núcleos lógicos: 4
* Compilador: GCC 13.3.0
* Flags de compilação: -O2 -Wall -Wextra -pthread

## Resultados

| Threads | Tempo (s) | Speedup | Eficiência |
| ------- | --------- | ------- | ---------- |
| 1       | 4.302892  | 1.00x   | 100%       |
| 2       | 2.651710  | 1.61x   | 80.5%      |
| 3       | 2.214420  | 1.94x   | 64.7%      |
| 4       | 2.925977  | 1.40x   | 35.0%      |

## Verificação de Corretude

A versão paralela foi comparada automaticamente com a versão sequencial utilizando tolerância de 1×10⁻⁶ para os valores em ponto flutuante. Em todos os testes executados o programa retornou a mensagem "Corretude: OK".

## Discussão

O speedup obtido não foi linear. Embora a execução com 2 e 3 threads tenha reduzido significativamente o tempo de execução em relação à versão com apenas 1 thread, o uso de 4 threads apresentou desempenho inferior ao obtido com 3 threads.

Esse comportamento pode ser explicado pelo overhead de criação e sincronização das threads, que cresce conforme o número de threads aumenta. Além disso, de acordo com a Lei de Amdahl, partes sequenciais do programa limitam o ganho máximo obtido pelo paralelismo. Outro fator importante é a competição por recursos de hardware, como cache e largura de banda de memória, que pode reduzir a eficiência quando muitas threads executam simultaneamente.

