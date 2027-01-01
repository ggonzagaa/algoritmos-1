/** 
 * @file tp1.cpp
 * @brief O arquivo 'tp1.cpp' se trata de uma implementação para a solução do problema proposto no primeiro trabalho prático
 * da disciplina de Algoritmos 1. O problema principal gira em torno de, dado um grafo, computar o maior ciclo e quantas formas
 * diferentes existem para esse ciclo de tamanho máximo.
 * • Para resolver o problema, foi criado uma classe grafo para representar o conjunto de vértices e arestas que o compõem.
 * A partir disso, foi implementado o algoritmo DFS de busca para percorrer o grafo e, a partir do atributo 
 * 'profundidade_max_vertices', realizar sucessivas verificações nas subárvores para computar o maior diametro existente.
 * Assim, como o grafo se trata de uma árvore, o maior ciclo é equivalente ao maior diametro do grafo + 1.
 * Por fim, para encontrar a quantidade de caminhos de tamanho máximo, criou-se o atributo
 * 'maneiras_totais' que é incrementado sempre que 'tam_caminho_candidato' == diametro_global.
 * @author Gabriel Gonzaga Rocha
 */

#include <stdio.h>
#include <iostream>
#include <vector>
#include <cassert>
#include <stdexcept>

long long diametro_global = 0;    ///< Atributo que representa o maior diametro encontrado no grafo até o momento.
long long maneiras_totais = 0;    ///< Atributo que representa a quantidade de caminhos==diametro encontrados no grafo até o momento.

class Grafo {
private:
    long long _num_vertices;    ///< Atributo que representa o número de vértices do grafo.

    /**
     * @brief Armazena a lista de adjacência do grafo. A posição i do vetor representa o vértice v
     *  e armazena um vetor com os ids dos vértices vizinhos de v.
     */
    std::vector<std::vector<int>> id_vertices;

    /**
     * @brief Armazena a cor do vértice v na posição i do vetor. A cor 'b' representa branco (ainda não visitado), 
     * a cor 'c' representa cinza (está sendo visitado) e a cor 'p' representa preto (já foi visitado).
     */
    std::vector<char> cores_vertices;

    /**
     * @brief Dado um vértice v, na posição i do vetor, armazena a profundidade máxima da subárvore que parte do vértice v.
     * Vale ressaltar que para folhas, esse valor é 0 por padrão.
     */
    std::vector<int> profundidade_max_vertices;

    /**
     * @brief Dado um vértice v, na posição i do vetor, armazena a quantidade de caminhos com 'profundidade_max' 
     * que partem do vértice v. Vale ressaltar que para folhas, esse valor é 1 por padrão.
     */
    std::vector<long long> qtd_caminhos_com_profundidade_max_vertices;
    
public:
    long long get_num_vertices(){
        return _num_vertices;
    }
    void set_num_vertices(long long num){
        _num_vertices = num;
    }
    std::vector<std::vector<int>>& get_id_vertices(){
        return id_vertices;
    }
    std::vector<char>& get_vertices_cores(){
        return cores_vertices;
    }
    std::vector<int>& get_vertices_profundidade_max(){
        return profundidade_max_vertices;
    }
    std::vector<long long>& get_vertices_qtd_caminhos_com_profundidade_max(){
        return qtd_caminhos_com_profundidade_max_vertices;
    }

    /**
     * @brief Construtor com atributo de grafo. Inicializa o numero de vértices do grafo e redimensiona seus vetores.
     */
    Grafo(int num_vertices){
        if(num_vertices < 2 || num_vertices > 1000000){
            throw std::invalid_argument("O número de vértices deve estar entre 2 e 1.000.000");
        }

        _num_vertices = num_vertices;
        id_vertices.resize(num_vertices + 1);
        cores_vertices.resize(num_vertices + 1);
        profundidade_max_vertices.resize(num_vertices + 1);
        qtd_caminhos_com_profundidade_max_vertices.resize(num_vertices + 1);

        int count=0;
        while(count <= num_vertices){
            cores_vertices[count]='b';
            count++;
        }
    }

    void preenche_grafo(int id_saida, int id_entrada){
        if((id_saida < 0 || id_saida > _num_vertices) || (id_entrada < 0 || id_entrada > _num_vertices)){
            throw std::invalid_argument("O id de saída e entrada devem estar entre 0 e o número de vértices");
        }
        
        id_vertices[id_saida].push_back(id_entrada);
        id_vertices[id_entrada].push_back(id_saida);
    }
};

void DFS(Grafo& G, int id_v){
    G.get_vertices_cores()[id_v] = 'c';
    G.get_vertices_profundidade_max()[id_v] = 0;
    G.get_vertices_qtd_caminhos_com_profundidade_max()[id_v] = 1;
    int tam_vizinhanca_v = G.get_id_vertices()[id_v].size();

    for(int i =0; i< tam_vizinhanca_v; i++){
        int id_vizinho = G.get_id_vertices()[id_v][i];

        if(G.get_vertices_cores()[id_vizinho] == 'b'){

            DFS(G, id_vizinho);
            /**
             * @brief 'tam_caminho_candidato' representa o tamanho da maior subárvore que parte do vértice v já descoberta
             * acrescido da profundidade do vizinho que a recursão está visitando no momento, acrescido de 1 para representar
             * a aresta (id_v, id_vizinho) 
             */
            long long tam_caminho_candidato = G.get_vertices_profundidade_max()[id_v] 
                                        + G.get_vertices_profundidade_max()[id_vizinho] + 1;
                                 
            /**
             * @brief 'num_caminhos_candidatos' representa a combinação da quantidade de caminhos que partem do vértice v 
             * e do vértice vizinho que possuem profundidade máxima.
             */
            long long num_caminhos_candidatos = G.get_vertices_qtd_caminhos_com_profundidade_max()[id_v] 
                                        * G.get_vertices_qtd_caminhos_com_profundidade_max()[id_vizinho];
            
            if(tam_caminho_candidato > diametro_global){
                diametro_global = tam_caminho_candidato;
                maneiras_totais = num_caminhos_candidatos;
            }
            else if(tam_caminho_candidato == diametro_global) maneiras_totais += num_caminhos_candidatos;

            if(G.get_vertices_profundidade_max()[id_vizinho] + 1> G.get_vertices_profundidade_max()[id_v]){
                G.get_vertices_profundidade_max()[id_v] = G.get_vertices_profundidade_max()[id_vizinho] + 1;
                G.get_vertices_qtd_caminhos_com_profundidade_max()[id_v] = G.get_vertices_qtd_caminhos_com_profundidade_max()[id_vizinho];
            }
            else if(G.get_vertices_profundidade_max()[id_vizinho] + 1 == G.get_vertices_profundidade_max()[id_v]){
            G.get_vertices_qtd_caminhos_com_profundidade_max()[id_v] += G.get_vertices_qtd_caminhos_com_profundidade_max()[id_vizinho];
            }
        }
    }
    G.get_vertices_cores()[id_v] = 'p';
}

void encontra_ciclomax_e_diametro(Grafo& G){
    DFS(G, 1);
    printf("%lld\n%lld\n", diametro_global+1, maneiras_totais);
}

int main(){
    try{
    int num_predios = 0;
    int predio1, predio2 = 0;
    scanf("%d", &num_predios);
    int count = 0;
    Grafo G(num_predios);

    while(count<num_predios-1){
        scanf("%d%d",&predio1,&predio2);
        G.preenche_grafo(predio1, predio2);
        count++;
    }
    encontra_ciclomax_e_diametro(G);

    }
    catch(const std::invalid_argument& e){
        std::cerr << e.what() << std::endl;
    }

    return 0;
}