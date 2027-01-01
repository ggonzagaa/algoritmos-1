/** 
 * @file tp2.cpp
 * @brief Implementação do Trabalho Prático 2 de Algoritmos 1, que consiste em um problema de busca de caminhos em um grafo ponderado.
 * O objetivo do trabalho é determinar o menor tempo que Artur consegue chegar na sala final sem ser alcançado por qualquer amigo.
 * Para resolver o problema, foram implementadas duas variações do algorimo de Dijkstra, uma para pré-processamento do grafo e outra para busca do caminho de Artur.
 * Por fim, entre os tempos candidatos, para encontrar o menor tempo que satisfaz o problema, foi utilizado uma busca binária.
 * @author Gabriel Gonzaga Rocha
 */

#include <stdio.h>
#include <iostream>
#include <vector>
#include <queue>
#include <cassert>
#include <stdexcept>

class Grafo {
private:
    long long _num_vertices;    ///< Atributo que representa o número de vértices do grafo.

    /**
     * @brief Armazena a lista de adjacência do grafo. A posição i do vetor representa um par onde o primeiro int representa o id do vértice vizinho
     * e o segundo int representa a distancia entre o vértice i e o vértice vizinho.
     */
    std::vector<std::vector<std::pair<int,int>>> vertices;

    /**
     * @brief Armazena a distância mínima encontrada até o momento para cada vértice do grafo. A posição i do vetor representa a distância mínima
     * encontrada para o vértice i.
     */
    std::vector<long long> distancias;
    
public:
    long long get_num_vertices(){
        return _num_vertices;
    }
    void set_num_vertices(long long num){
        _num_vertices = num;
    }
    std::vector<std::vector<std::pair<int,int>>>& get_vertices(){
        return vertices;
    }
    std::vector<long long>& get_distancias(){
        return distancias;
    }
    void set_distancia(int id_v, int distancia){
        distancias[id_v] = distancia;
    }

    /**
     * @brief Construtor com atributo de grafo. Inicializa o numero de vértices do grafo e redimensiona seus vetores.
     */
    Grafo(int num_vertices){
        if(num_vertices < 2 || num_vertices > 100000){
            throw std::invalid_argument("Construtor: O número de vértices deve estar em um intervalo válido");
        }
        _num_vertices = num_vertices;
        vertices.resize(num_vertices + 1);
        distancias.resize(num_vertices + 1);
    }

    /**
     * @brief preenche o grafo com um vértice de saída, entrada e a distância entre eles, a ser armazenado no par e adicionado à respectiva lista de adjacência.
     */
    void preenche_grafo(int id_saida, int id_entrada, int distancia){
        if((id_saida < 0 || id_saida > _num_vertices) || (id_entrada < 0 || id_entrada > _num_vertices)){
            throw std::invalid_argument("O id de saída e entrada devem estar entre 0 e o número de vértices");
        } else if(distancia < 1 || distancia > 20000){
            throw std::invalid_argument("A distância entre os vértices deve estar entre um intervalo válido");
        }
        
        vertices[id_saida].push_back(std::make_pair(id_entrada, distancia));
        vertices[id_entrada].push_back(std::make_pair(id_saida, distancia));
    }
};

/**
 * @brief Função que realiza o relaxamento do algoritmo de Dijkstra. Verifica se a distancia do vértice u somada ao peso da aresta u_v é menor que a distância atual
 * do vértice v, encontrada até o momento. Se for menor, atualiza a distância do vértice v e retorna true. Caso contrário, retorna false.
 */
bool relax_dijkstra(int u, int v, int peso_u_v, std::vector<long long>& distancias){
    if(distancias[u] + peso_u_v < distancias[v]){
        distancias[v] = distancias[u] + peso_u_v;
        return true;
    }
    return false;
}

/**
 * @brief Implementação modificada do algoritmo de Dijkstra para pré-processamento do grafo. Este método é responsável por calcular as distâncias mínimas
 * dos amigos até cada um dos vértices do grafo, considerando que os amigos se movem duas vezes mais lentos.
 */
void dijkstra_pre_processamento(Grafo& G, std::vector<int>vetor_amigos){

    /**
     * @brief Fila de prioridade que armazena pares de distância e id do vértice, respectivamente.
     * A fila é ordenada de forma crescente com base na distância (primeiro atributo do par).
     */
    std::priority_queue<std::pair<long long, int>, std::vector<std::pair<long long, int>>,std::greater<std::pair<long long, int>>> minHeap;

    if(vetor_amigos.size()>=1){
        for(int i=1; i<=G.get_num_vertices(); i++){
            G.get_distancias()[i] = 1000000000000LL;
        }
        for(int i=0; i<vetor_amigos.size(); i++){
            G.get_distancias()[vetor_amigos[i]] = 0;
            minHeap.push({0, vetor_amigos[i]});
        }

        while(!minHeap.empty()){
            long long dist_amigo = minHeap.top().first;
            int id_amigo = minHeap.top().second;
            minHeap.pop();
            if(dist_amigo > G.get_distancias()[id_amigo]) continue;

            for(int i=0; i<G.get_vertices()[id_amigo].size(); i++){
                int id_vizinho = G.get_vertices()[id_amigo][i].first;
                int peso_aresta = 2 * G.get_vertices()[id_amigo][i].second; //multiplicado por 2, pois amigos se movem 2 vezes mais lentos

                if(relax_dijkstra(id_amigo, id_vizinho, peso_aresta, G.get_distancias())){
                    minHeap.push({G.get_distancias()[id_vizinho], id_vizinho});
                }
            }
        }
    }
}

/**
 * @brief Implementação modificada do algoritmo de Dijkstra para busca do caminho de Artur. Este método é responsável por verificar se Artur consegue chegar na sala final
 * antes de qualquer amigo, dado que ele saiu @param tempo_candidato mais cedo.
 */
bool dijkstra_busca_artur(Grafo& G, long long tempo_candidato){

    /**
     * @brief Fila de prioridade que armazena pares de distância e id do vértice, respectivamente.
     * A fila é ordenada de forma crescente com base na distância (primeiro atributo do par).
     */
    std::priority_queue<std::pair<long long, int>, std::vector<std::pair<long long, int>>,std::greater<std::pair<long long, int>>> minHeap;

    /**
     * @brief Vetor que armazena as distâncias mínimas de Artur até cada um dos vértices do grafo. Este vetor foi construido de forma local para evitar
     * que as distâncias mínimas dos amigos sejam sobrescritas durante a execução do algoritmo de Dijkstra para Artur, facilitando as comparações.
     */
    std::vector<long long> distancias_artur;
    distancias_artur.resize(G.get_num_vertices() + 1);

    distancias_artur[1] = 0;
    for(int i=2; i<=G.get_num_vertices(); i++){
        distancias_artur[i] = 1000000000000LL;
    }
    minHeap.push({0,1});
    while(!minHeap.empty()){

        long long dist_v = minHeap.top().first;
        int id_v = minHeap.top().second;
        minHeap.pop();
        if(id_v == G.get_num_vertices()) return true;
        if(dist_v > distancias_artur[id_v]) continue;

        for(int i=0; i<G.get_vertices()[id_v].size(); i++){
            int id_vizinho = G.get_vertices()[id_v][i].first;
            int peso_aresta = G.get_vertices()[id_v][i].second;
            long long nova_dist = distancias_artur[id_v] + peso_aresta;

            if(nova_dist - tempo_candidato <= G.get_distancias()[id_vizinho]){
                if(relax_dijkstra(id_v, id_vizinho, peso_aresta, distancias_artur)){
                    minHeap.push({nova_dist, id_vizinho});
                }
            }
        }
    }
    return false;
}

int main() {

    try{
    //inicializações
    int num_salas, num_corredores, num_amigos = 0;
    scanf("%d%d%d", &num_salas, &num_corredores, &num_amigos);
    Grafo G(num_salas);
    std::vector<int> vetor_amigos;

        for(int i=0; i < num_corredores; i++){
        int sala1, sala2, distancia;
        scanf("%d%d%d", &sala1, &sala2, &distancia);
        G.preenche_grafo(sala1, sala2, distancia);
    }

    for(int j=0; j<num_amigos; j++){
        int id_amigo;
        scanf("%d", &id_amigo);
        vetor_amigos.push_back(id_amigo);
    }

    //pré processamento do grafo para marcar as distancias minimas dos amigos
    dijkstra_pre_processamento(G, vetor_amigos);

    //busca binária para encontrar o menor tempo que Artur consegue chegar na sala final
    long long esquerda = 0, direita = 1000000000000LL, tempo_final = -1;

    while(esquerda <= direita){
        long long tempo_candidato = (esquerda + direita) / 2;
        if(dijkstra_busca_artur(G, tempo_candidato)){
            tempo_final = tempo_candidato;
            direita = tempo_candidato - 1;
        } else {
            esquerda = tempo_candidato + 1;
        }
    }

    printf("%lld\n", tempo_final);

    } catch(const std::invalid_argument& e){
        std::cerr << e.what() << std::endl;
    }

    return 0;
}