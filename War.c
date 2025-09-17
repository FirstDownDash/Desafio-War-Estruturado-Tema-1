#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// --- Constantes e Estruturas de Dados ---

#define DECK_SIZE 52
#define HAND_SIZE 52 // Um jogador pode ter todas as cartas
#define MAX_ROUNDS 5000 // Limite para evitar loop infinito

// Estrutura para representar uma única carta
typedef struct {
    char* suit; // Naipe (Paus, Ouros, Copas, Espadas)
    char* rank_name; // Nome do valor (Ás, 2, 3, ..., Rei)
    int value; // Valor numérico para comparação (2-14)
} Card;

// Estrutura para representar a mão de um jogador
typedef struct {
    Card cards[HAND_SIZE];
    int card_count;
} Player;


// --- Protótipos das Funções ---

// Funções de manipulação do baralho e das cartas
void initialize_deck(Card deck[]);
void shuffle_deck(Card deck[], int size);
void deal_cards(Card deck[], Player *p1, Player *p2);
void print_card(Card c);

// Funções de jogabilidade
void play_round(Player *p1, Player *p2);
void handle_war(Player *p1, Player *p2, Card pot[], int pot_size);
void add_cards_to_winner(Player *winner, Card cards_to_add[], int count);

// --- Função Principal ---

int main() {
    // Inicializa o gerador de números aleatórios
    srand(time(NULL));

    Card deck[DECK_SIZE];
    Player player1, player2;

    // 1. Preparar o jogo
    initialize_deck(deck);
    shuffle_deck(deck, DECK_SIZE);
    deal_cards(deck, &player1, &player2);

    printf("=========================================\n");
    printf("        BEM-VINDO AO JOGO WAR (BATALHA)    \n");
    printf("=========================================\n\n");
    printf("Pressione Enter para iniciar cada rodada...\n");
    getchar(); // Pausa inicial

    int round_count = 0;
    // 2. Loop principal do jogo
    while (player1.card_count > 0 && player2.card_count > 0 && round_count < MAX_ROUNDS) {
        round_count++;
        printf("\n--- Rodada %d ---\n", round_count);
        printf("Jogador 1: %d cartas | Jogador 2: %d cartas\n", player1.card_count, player2.card_count);
        
        play_round(&player1, &player2);

        // Verifica se algum jogador ficou sem cartas
        if (player1.card_count == 0 || player2.card_count == 0) {
            break;
        }
        
        printf("---------------------------------------\n");
        getchar(); // Pausa entre as rodadas
    }

    // 3. Determinar e anunciar o vencedor
    printf("\n================ FIM DE JOGO ================\n");
    if (round_count >= MAX_ROUNDS) {
        printf("Limite de %d rodadas atingido!\n", MAX_ROUNDS);
    }

    if (player1.card_count > player2.card_count) {
        printf("JOGADOR 1 VENCEU O JOGO com %d cartas!\n", player1.card_count);
    } else if (player2.card_count > player1.card_count) {
        printf("JOGADOR 2 VENCEU O JOGO com %d cartas!\n", player2.card_count);
    } else {
        printf("O JOGO TERMINOU EM EMPATE!\n");
    }
    printf("=========================================\n");

    return 0;
}


// --- Implementação das Funções ---

/**
 * @brief Preenche um array de cartas para criar um baralho padrão de 52 cartas.
 */
void initialize_deck(Card deck[]) {
    char* suits[] = {"Paus", "Ouros", "Copas", "Espadas"};
    char* rank_names[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Valete", "Dama", "Rei", "As"};
    int card_index = 0;
    for (int s = 0; s < 4; s++) {
        for (int r = 0; r < 13; r++) {
            deck[card_index].suit = suits[s];
            deck[card_index].rank_name = rank_names[r];
            deck[card_index].value = r + 2; // Valores de 2 a 14 (Ás é o mais alto)
            card_index++;
        }
    }
}

/**
 * @brief Embaralha um array de cartas usando o algoritmo Fisher-Yates.
 */
void shuffle_deck(Card deck[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

/**
 * @brief Distribui as cartas de um baralho para dois jogadores.
 */
void deal_cards(Card deck[], Player *p1, Player *p2) {
    p1->card_count = 0;
    p2->card_count = 0;
    for (int i = 0; i < DECK_SIZE; i++) {
        if (i % 2 == 0) {
            p1->cards[p1->card_count++] = deck[i];
        } else {
            p2->cards[p2->card_count++] = deck[i];
        }
    }
}

/**
 * @brief Imprime o nome e o naipe de uma carta.
 */
void print_card(Card c) {
    printf("%s de %s (Valor: %d)", c.rank_name, c.suit, c.value);
}

/**
 * @brief Executa uma rodada padrão do jogo.
 */
void play_round(Player *p1, Player *p2) {
    // Pega a carta do topo de cada jogador
    Card p1_card = p1->cards[0];
    Card p2_card = p2->cards[0];

    // Remove a carta da mão (deslocando o array)
    for (int i = 0; i < p1->card_count - 1; i++) {
        p1->cards[i] = p1->cards[i + 1];
    }
    p1->card_count--;

    for (int i = 0; i < p2->card_count - 1; i++) {
        p2->cards[i] = p2->cards[i + 1];
    }
    p2->card_count--;

    printf("Jogador 1 joga: ");
    print_card(p1_card);
    printf("\n");

    printf("Jogador 2 joga: ");
    print_card(p2_card);
    printf("\n\n");

    // Compara as cartas
    if (p1_card.value > p2_card.value) {
        printf("Jogador 1 vence a rodada!\n");
        Card won_cards[] = {p1_card, p2_card};
        add_cards_to_winner(p1, won_cards, 2);
    } else if (p2_card.value > p1_card.value) {
        printf("Jogador 2 vence a rodada!\n");
        Card won_cards[] = {p2_card, p1_card};
        add_cards_to_winner(p2, won_cards, 2);
    } else {
        printf("### GUERRA! ###\n");
        Card pot[] = {p1_card, p2_card};
        handle_war(p1, p2, pot, 2);
    }
}

/**
 * @brief Lida com a lógica de uma "guerra" quando as cartas são iguais.
 */
void handle_war(Player *p1, Player *p2, Card pot[], int pot_size) {
    // Verifica se os jogadores têm cartas suficientes para a guerra
    if (p1->card_count < 4 || p2->card_count < 4) {
        // Se um jogador não tem cartas suficientes, ele perde
        if (p1->card_count < 4) p1->card_count = 0;
        if (p2->card_count < 4) p2->card_count = 0;
        printf("Um dos jogadores não tem cartas suficientes para a guerra!\n");
        return;
    }

    printf("Cada jogador coloca 3 cartas viradas para baixo e 1 para cima.\n");

    // Adiciona as 3 cartas de cada jogador ao pote
    Card new_pot[10]; // 2 cartas iniciais + 3 de p1 + 3 de p2 + 2 novas
    memcpy(new_pot, pot, pot_size * sizeof(Card));
    int current_pot_size = pot_size;
    
    for (int i = 0; i < 3; i++) {
        new_pot[current_pot_size++] = p1->cards[i];
        new_pot[current_pot_size++] = p2->cards[i];
    }

    // Remove as 3 cartas da mão de cada um
    for(int i = 0; i < p1->card_count - 3; i++) p1->cards[i] = p1->cards[i + 3];
    p1->card_count -= 3;
    for(int i = 0; i < p2->card_count - 3; i++) p2->cards[i] = p2->cards[i + 3];
    p2->card_count -= 3;
    
    // Joga a quarta carta
    Card p1_war_card = p1->cards[0];
    Card p2_war_card = p2->cards[0];
    for(int i = 0; i < p1->card_count - 1; i++) p1->cards[i] = p1->cards[i + 1];
    p1->card_count--;
    for(int i = 0; i < p2->card_count - 1; i++) p2->cards[i] = p2->cards[i + 1];
    p2->card_count--;

    new_pot[current_pot_size++] = p1_war_card;
    new_pot[current_pot_size++] = p2_war_card;

    printf("Jogador 1 vira: "); print_card(p1_war_card); printf("\n");
    printf("Jogador 2 vira: "); print_card(p2_war_card); printf("\n\n");

    if (p1_war_card.value > p2_war_card.value) {
        printf("Jogador 1 vence a guerra e leva %d cartas!\n", current_pot_size);
        add_cards_to_winner(p1, new_pot, current_pot_size);
    } else if (p2_war_card.value > p1_war_card.value) {
        printf("Jogador 2 vence a guerra e leva %d cartas!\n", current_pot_size);
        add_cards_to_winner(p2, new_pot, current_pot_size);
    } else {
        printf("### GUERRA NOVAMENTE! ###\n");
        handle_war(p1, p2, new_pot, current_pot_size); // Chamada recursiva para nova guerra
    }
}

/**
 * @brief Adiciona um conjunto de cartas ao fundo do monte de um jogador.
 */
void add_cards_to_winner(Player *winner, Card cards_to_add[], int count) {
    for (int i = 0; i < count; i++) {
        if (winner->card_count < HAND_SIZE) {
            winner->cards[winner->card_count++] = cards_to_add[i];
        }
    }
}