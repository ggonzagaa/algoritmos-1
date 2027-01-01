<p align="center">
  <sub>BR  |  US<sub>
</p>

## Português

# TP3 - Frog Jump

Trabalho prático 3 da disciplina de Algoritmos 1 da UFMG, feito no semestre 2026/2.

### Sobre o trabalho

Um sapo quer atravessar um rio que é largo demais para ser cruzado com um único salto. No caminho existem algumas pedras, todas em linha reta, que ele pode usar como apoio.

O sapo consegue dar dois tipos de salto: um curto, que alcança uma distância menor, e um longo, que vai mais longe. O problema é que os saltos longos cansam, então ele só consegue dar um certo número deles seguidos. Depois disso, precisa dar pelo menos um salto curto antes de voltar a dar saltos longos, ou então já ter chegado na outra margem.

O programa recebe a largura do rio, a posição das pedras, o alcance de cada tipo de salto e o limite de saltos longos seguidos. Com isso, ele precisa dizer qual é o menor número de saltos para o sapo chegar ao outro lado, ou avisar que a travessia é impossível.

### O que foi estudado

O trabalho faz parte da última etapa da disciplina, que trata de paradigmas de projeto de algoritmos. Diferente dos trabalhos anteriores, aqui a solução não usa grafos, e sim programação dinâmica. A ideia é resolver o problema aos poucos, guardando para cada pedra o menor número de saltos para chegar até ela, levando em conta quantos saltos longos seguidos o sapo já deu.

Como podem existir até cem mil pedras, testar todas as combinações de saltos não é uma opção. A solução precisa aproveitar os resultados já calculados para caber no limite de tempo, então o trabalho também exigiu atenção com a complexidade do algoritmo e com o uso de memória.

O código foi escrito em C++, em um único arquivo.

### Como rodar

```
g++ -O2 tp3.cpp -o tp3
./tp3 < entrada.txt
```

Este trabalho não tem uma documentação separada. A explicação das funções e os detalhes da implementação estão nos comentários do próprio código, no arquivo `tp3.cpp`.

## Autoria

O trabalho realizado foi feito interamente por mim (Gabriel Gonzaga Rocha). Assim como descrito nas especificações do trabalho, o uso de Inteligencia Artificial para geração de código foi vetado, sendo utilizada apenas como ferramenta de pesquisa e orientação.

---

## English

# TP3 - Frog Jump

Practical assignment 3 for the Algorithms 1 course at UFMG, done in the 2026/2 semester.

### About the assignment

A frog wants to cross a river that is too wide to be crossed in a single jump. Along the way there are some stones, all in a straight line, that it can use as support.

The frog can make two types of jump: a short one, which covers a smaller distance, and a long one, which goes further. The problem is that long jumps are tiring, so it can only make a certain number of them in a row. After that, it needs to make at least one short jump before it can make long jumps again, or it must have already reached the other bank.

The program receives the width of the river, the position of the stones, the reach of each type of jump and the limit of long jumps in a row. With that, it needs to say what the smallest number of jumps is for the frog to reach the other side, or report that the crossing is impossible.

### What was studied

The assignment is part of the last section of the course, which covers algorithm design paradigms. Unlike the previous assignments, the solution here does not use graphs, but dynamic programming. The idea is to solve the problem step by step, storing for each stone the smallest number of jumps needed to reach it, taking into account how many long jumps in a row the frog has already made.

Since there can be up to one hundred thousand stones, testing every combination of jumps is not an option. The solution needs to reuse results that were already computed to fit in the time limit, so the assignment also required paying attention to the algorithm's complexity and to memory usage.

The code was written in C++, in a single file.

### How to run

```
g++ -O2 tp3.cpp -o tp3
./tp3 < input.txt
```

This assignment does not have separate documentation. The explanation of the functions and the implementation details are in the comments inside the code, in the `tp3.cpp` file. For now, these comments are written only in Portuguese.

## Authorship

The work presented here was carried out entirely by me (Gabriel Gonzaga Rocha). As per the project specifications, the use of artificial intelligence for code generation was prohibited; AI was used solely as a tool for research and guidance.