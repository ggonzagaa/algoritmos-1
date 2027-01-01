
/** 
 * @file tp3.cpp
 * @brief Implementação do TP3 de Algoritmos 1, que consiste em um problema de programação dinâmica.
 * O objetivo do trabalho é determinar o menor número de saltos possível para que um sapo atravesse um rio.
 * Para resolvê-lo, foi implementada a estratégia bottom-up, realizando as operações necessárias para cada pedra indo de 1 a N,
 * considerando a subestrutura ótima da chegada do sapo em cada uma dessas pedras.
 * @author Gabriel Gonzaga Rocha
 */
#include <iostream>
#include <vector>
#include <deque>

int main(){
    /**
     * @brief Declaração e inicialização das variaveis do problema
     */
    int N= 0, K = 0;
    long long X = 0, Y = 0, M = 0;
    scanf("%d%lld%d", &N, &M, &K);

    std::vector<long long> P(N+2);
    P[0] = 1;
    P[N+1] = M;
    for(int i = 1; i <= N; i++){
        scanf("%lld", &P[i]);
    }

    scanf("%lld%lld", &X, &Y);

    /**
     * @brief A matriz de Programação Dinâmica (dp) armazenara o menor número de saltos 
     * para alcançar a posição com diferentes numeros de saltos longos consecutivos acumulados.
     */
    std::vector<std::vector<int>>dp(N+2);
    for(int i = 0; i <= N+1; i++){
        dp[i].resize(K+1, 1e9);
    }
    dp[0][0] = 0;
    
    /**
     * @brief Para armazenar o indice pedras alcançáveis em cada momento para saltos curtos e longos, foi utilizada a estrutura das filas monotonicas, pois elas permitem que seja possível
     * acessar o melhor elemento de cada fila e remover elementos piores do final da fila em tempo constante, quando necessário.
     * Essas filas armazenam os valores, em ordem crescente do valor de dp (mínimo numero de saltos para alcançar a pedra que está sendo calculada no momento)
     */
    std::deque<int> q_curto;
    std::vector<std::deque<int>> q_longo(K + 1);

    q_curto.push_back(0);
    q_longo[0].push_back(0);

    //loop principal
    for(int i = 1; i <= N+1; i++){
        /**
         * @brief Esse trecho remove da fila de saltos curtos todas as pedras que não são mais alcançáveis com um salto curto em direção a pedra i
         */
        while(!q_curto.empty() && P[i] - P[q_curto.front()] > X){
            q_curto.pop_front();
        }

        /**
         * @brief Esse trecho calcula o menor número total de saltos para alcançar a pedra i terminando com um salto curto
         */
        if (!q_curto.empty()) {
            int pedra_candidata = q_curto.front();
            int min_pedra_candidata = 1e9;
            for (int j = 0; j <= K; j++) {
                min_pedra_candidata = std::min(min_pedra_candidata, dp[pedra_candidata][j]);
            }
            if (min_pedra_candidata != 1e9) {
                dp[i][0] = 1 + min_pedra_candidata;
            } //se for igual, nenhum dos minimos encontrados é valido, dp para i a partir de pedra_candidata é inalcançavel, pois pedra_candidata é inalcançavel
        }
        
        /**
         * @brief Esse trecho remove da fila de saltos longos todas as pedras que não são mais alcançáveis com um salto longo em direção a pedra i
         */
        for(int j = 0; j <= K; j++){
            while(!q_longo[j].empty() && P[i] - P[q_longo[j].front()] > Y){
                q_longo[j].pop_front();
            }
        }

        /**
         * @brief Esse trecho calcula o menor número total de saltos para alcançar a pedra i terminando com j saltos longos consecutivos acumulados
         */
        for (int j = 1; j <= K; j++) {
            if (!q_longo[j - 1].empty()) {
                int pedra_origem = q_longo[j - 1].front(); //melhor pedra de origem alcançavel com j-1 saltos longos
                if (dp[pedra_origem][j - 1] != 1e9) {
                    dp[i][j] = 1 + dp[pedra_origem][j - 1]; //melhor dp para a pedra i com j saltos longos
                }
            }
        }

        /**
         * @brief Esse trecho encontra o menor número de saltos para alcançar a pedra i, considerando todos os saltos
         */
        int menor_num_saltos_pedra_i = 1e9;
        for (int j = 0; j <= K; j++) {
            menor_num_saltos_pedra_i = std::min(menor_num_saltos_pedra_i, dp[i][j]);
        }

        /**
         * @brief Esse trecho avalia todas as pedras alcançáveis com saltos curtos e compara seu dp com o dp da pedra i.
         * Se o dp da pedra i for menor, a pedra i é adicionada à fila de saltos curtos, removendo as pedras piores do final da fila,
         * que nao sao mais necessarias.
         */
        if (menor_num_saltos_pedra_i != 1e9) {
            while (!q_curto.empty()) {
                int pior_pedra = q_curto.back();
                int melhor_num_pior_pedra = 1e9;

                for (int j = 0; j <= K; j++) {
                    melhor_num_pior_pedra = std::min(melhor_num_pior_pedra, dp[pior_pedra][j]);
                }

                if (melhor_num_pior_pedra >= menor_num_saltos_pedra_i) {
                    q_curto.pop_back(); // Remove elementos piores do final
                } else break;
            }
            q_curto.push_back(i);
        }

        /**
         * @brief Esse trecho seleciona todas as pedras alcançaveis com saltos longos e compara seu dp com o dp da pedra i.
         * Se o dp da pedra i for menor, a pedra i é adicionada a fila de saltos longos, removendo as pedras piores do final da fila,
         * que nao sao mais necessarias.
         */
        for (int j = 0; j <= K; j++) {
            if (dp[i][j] != 1e9) {
                while (!q_longo[j].empty() && dp[q_longo[j].back()][j] >= dp[i][j]) {
                    q_longo[j].pop_back(); // Remove elementos piores do final
                }
                q_longo[j].push_back(i);
            }
        }
    }

    int aux = 1e9;
    for(int i = 0; i <= K; i++){
        int min_encontrado = dp[N+1][i];
        if(min_encontrado < aux){
            aux = min_encontrado;
        }
    }
    
    int resp =0;
    if(aux == 1e9){
        resp = -1;
    }else{
        resp = aux;
    }

    printf("%d\n", resp);
    return 0;
}