/* RANDOM HORSE RACE - C console game */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define COUNT 5
#define FINISH 100

typedef struct {
    int speed, stamina, luck;
    int distance;
    float odds;
} Horse;

void create_horses(Horse h[]) {
    for (int i = 0; i < COUNT; i++) {
        h[i].speed = rand() % 10 + 1;
        h[i].stamina = rand() % 10 + 1;
        h[i].luck = rand() % 10 + 1;  // Hidden stat
        h[i].distance = 0;
        h[i].odds = 6.0f - (h[i].speed + h[i].stamina) * 0.15f;
    }
}

int run_race(Horse h[]) {
    int turn = 0;

    while (1) {
        turn++;
        printf("\n--- TURN %d ---\n", turn);

        for (int i = 0; i < COUNT; i++) {
            int move = rand() % 10 + 1;
            if (rand() % 30 < h[i].speed) move++;
            if (turn > 8 && rand() % 30 < h[i].stamina) move++;
            if (rand() % 60 < h[i].luck) move++;
            h[i].distance += move;

            printf("%d |", i + 1);
            int bar = h[i].distance / 5;
            if (bar > 20) bar = 20;
            for (int j = 0; j < 20; j++)
                putchar(j < bar ? '=' : '-');
            printf("> %dm\n", h[i].distance);
        }

        // Once the finish line is reached, the farthest horse wins.
        int winner = 0;
        for (int i = 1; i < COUNT; i++) {
            if (h[i].distance > h[winner].distance) winner = i;
        }
        if (h[winner].distance >= FINISH) return winner;
    }
}

int main(void) {
    srand((unsigned)time(NULL));
    int money = 1000, games = 0, wins = 0;

    while (money >= 100) {
        Horse horse[COUNT];
        create_horses(horse);

        printf("\n===== RANDOM HORSE RACE =====\n");
        printf("Money: %d G\n", money);
        printf("Horse  Speed  Stamina  Odds\n");
        for (int i = 0; i < COUNT; i++) {
            printf("  %d      %2d      %2d     %.2fx\n",
                   i + 1, horse[i].speed, horse[i].stamina, horse[i].odds);
        }

        int pick, bet;
        printf("Pick horse (1-5, 0 to quit): ");
        if (scanf_s("%d", &pick) != 1 || pick == 0) break;
        if (pick < 1 || pick > COUNT) {
            printf("Please choose 1-5.\n");
            continue;
        }

        printf("Bet (100-%d G): ", money);
        if (scanf_s("%d", &bet) != 1) break;
        if (bet < 100 || bet > money) {
            printf("Invalid bet.\n");
            continue;
        }

        money -= bet;
        int winner = run_race(horse);
        games++;

        printf("\nWinner: Horse %d!\n", winner + 1);
        if (winner == pick - 1) {
            int reward = (int)(bet * horse[winner].odds + 0.5f);
            money += reward;
            wins++;
            printf("Correct! Payout: %d G\n", reward);
        } else {
            printf("Incorrect! Lost: %d G\n", bet);
        }
        printf("Money: %d G | Games: %d | Wins: %d\n", money, games, wins);
    }

    printf("\nGame finished. Final money: %d G\n", money);
    return 0;
}
