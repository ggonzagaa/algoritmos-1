<p align="center">
  <sub>BR  |  US<sub>
</p>

## Português

# TP1 - Na Tora

Trabalho prático 1 da disciplina de Algoritmos 1 da UFMG, feito no semestre 2026/2.

### Sobre o trabalho

O problema se passa em um campus universitário com vários prédios. Os prédios são ligados por caminhos de mão dupla, e existe exatamente um jeito de ir de um prédio a qualquer outro sem repetir caminho. Ou seja, não existe nenhum ciclo no campus.

Um grupo de alunos decide construir um caminho clandestino entre dois prédios. Esse novo caminho acaba criando um ciclo, e os alunos escolheram os dois prédios de forma que esse ciclo passe pelo maior número possível de prédios.

O programa recebe a lista de prédios e caminhos do campus e precisa responder duas perguntas:

- qual é o tamanho do maior ciclo que pode ser criado com um único caminho novo;
- de quantas formas diferentes dá para construir um caminho que gere um ciclo desse tamanho.

### O que foi estudado

O trabalho faz parte da etapa da disciplina sobre grafos. O campus pode ser visto como uma árvore, e a ideia principal é perceber que o maior ciclo possível tem uma relação direta com o caminho mais longo que existe dentro dessa árvore.

Como a entrada pode ter até um milhão de prédios, não dá para testar todos os pares possíveis. A solução precisa percorrer o grafo poucas vezes para caber no limite de tempo, então o trabalho também exigiu atenção com a complexidade do algoritmo e com o uso de memória.

O código foi escrito em C++, em um único arquivo.

### Como rodar

```
g++ -O2 tp1.cpp -o tp1
./tp1 < entrada.txt
```

Este trabalho não tem uma documentação separada. A explicação das funções e os detalhes da implementação estão nos comentários do próprio código, no arquivo `tp1.cpp`.

## Autoria

O trabalho realizado foi feito interamente por mim (Gabriel Gonzaga Rocha). Assim como descrito nas especificações do trabalho, o uso de Inteligencia Artificial para geração de código foi vetado, sendo utilizada apenas como ferramenta de pesquisa e orientação.

---

## English

## TP1 - Na Tora

Practical assignment 1 for the Algorithms 1 course at UFMG, done in the 2026/2 semester.

### About the assignment

The problem takes place on a university campus with several buildings. The buildings are connected by two-way paths, and there is exactly one way to get from one building to any other without repeating a path. In other words, there is no cycle on the campus.

A group of students decides to build a secret path between two buildings. This new path ends up creating a cycle, and the students chose the two buildings so that this cycle goes through as many buildings as possible.

The program receives the list of buildings and paths on the campus and has to answer two questions:

- what is the size of the largest cycle that can be created with a single new path;
- in how many different ways a path can be built to create a cycle of that size.

### What was studied

The assignment is part of the graphs section of the course. The campus can be seen as a tree, and the main idea is to notice that the largest possible cycle is directly related to the longest path inside that tree.

Since the input can have up to one million buildings, testing every possible pair is not an option. The solution needs to go through the graph only a few times to fit in the time limit, so the assignment also required paying attention to the algorithm's complexity and to memory usage.

The code was written in C++, in a single file.

### How to run

```
g++ -O2 tp1.cpp -o tp1
./tp1 < input.txt
```

This assignment does not have separate documentation. The explanation of the functions and the implementation details are in the comments inside the code, in the `tp1.cpp` file. For now, these comments are written only in Portuguese.

## Authorship

The work presented here was carried out entirely by me (Gabriel Gonzaga Rocha). As per the project specifications, the use of artificial intelligence for code generation was prohibited; AI was used solely as a tool for research and guidance.