<p align="center">
  <sub>BR  |  US<sub>
</p>

## Português

# TP2 - Copa Alan Turing

Trabalho prático 2 da disciplina de Algoritmos 1 da UFMG, feito no semestre 2026/2.

### Sobre o trabalho

Artur torce para um time que acabou de ser eliminado de um campeonato, e ele quer sair da universidade sem cruzar com nenhum dos amigos que com certeza vão zoar com ele.

O campus é representado por salas ligadas por corredores, e cada corredor tem uma distância. Artur está em aula em uma sala e precisa chegar até a saída, que fica em outra. Os amigos estão espalhados por outras salas e, assim que a aula acaba, todos saem ao mesmo tempo procurando por ele pelo caminho mais curto. Artur é mais rápido que os amigos e percorre cada corredor na metade do tempo que eles levam.

Se algum amigo chega a uma sala antes de Artur, ele não pode mais passar por ali. Se os dois chegam ao mesmo tempo, não tem problema. Como Artur não quer perder muita aula, o programa precisa descobrir o mínimo de tempo que ele precisa sair mais cedo para conseguir chegar à saída sem ser pego.

### O que foi estudado

O trabalho faz parte da etapa da disciplina sobre grafos, agora com corredores de tamanhos diferentes. A ideia central é calcular caminhos mínimos, tanto para Artur quanto para os amigos, e usar essas distâncias para saber por quais salas ele ainda consegue passar a tempo.

Como o campus pode ter até cem mil salas e cem mil corredores, a solução precisa ser eficiente para caber no limite de tempo, então o trabalho também exigiu atenção com a complexidade do algoritmo e com o uso de memória.

O código foi escrito em C++, em um único arquivo.

### Como rodar

```
g++ -O2 tp2.cpp -o tp2
./tp2 < entrada.txt
```

Este trabalho não tem uma documentação separada. A explicação das funções e os detalhes da implementação estão nos comentários do próprio código, no arquivo `tp2.cpp`.

## Autoria

O trabalho realizado foi feito interamente por mim (Gabriel Gonzaga Rocha). Assim como descrito nas especificações do trabalho, o uso de Inteligencia Artificial para geração de código foi vetado, sendo utilizada apenas como ferramenta de pesquisa e orientação.

---

## English

## TP2 - Alan Turing Cup

Practical assignment 2 for the Algorithms 1 course at UFMG, done in the 2026/2 semester.

### About the assignment

Artur supports a team that has just been knocked out of a tournament, and he wants to leave the university without running into any of the friends who will definitely make fun of him.

The campus is represented by rooms connected by hallways, and each hallway has a distance. Artur is in class in one room and needs to get to the exit, which is in another. His friends are spread across other rooms and, as soon as class ends, they all leave at the same time looking for him along the shortest path. Artur is faster than his friends and goes through each hallway in half the time they take.

If a friend reaches a room before Artur, he can no longer pass through it. If both arrive at the same time, that is fine. Since Artur does not want to miss too much class, the program needs to find the minimum amount of time he has to leave early to reach the exit without getting caught.

### What was studied

The assignment is part of the graphs section of the course, now with hallways of different lengths. The central idea is to compute shortest paths, both for Artur and for his friends, and use those distances to know which rooms he can still pass through in time.

Since the campus can have up to one hundred thousand rooms and one hundred thousand hallways, the solution needs to be efficient to fit in the time limit, so the assignment also required paying attention to the algorithm's complexity and to memory usage.

The code was written in C++, in a single file.

### How to run

```
g++ -O2 tp2.cpp -o tp2
./tp2 < input.txt
```

This assignment does not have separate documentation. The explanation of the functions and the implementation details are in the comments inside the code, in the `tp2.cpp` file. For now, these comments are written only in Portuguese.

## Authorship

The work presented here was carried out entirely by me (Gabriel Gonzaga Rocha). As per the project specifications, the use of artificial intelligence for code generation was prohibited; AI was used solely as a tool for research and guidance.