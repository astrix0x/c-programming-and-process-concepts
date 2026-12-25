#include <stdio.h>
#include <pthread.h>

int bank_balance = 1000;  

void *deposit(void *arg) {
    for (int i = 0; i < 100000; i++)
        bank_balance += 10;
    return NULL;
}

void *withdraw(void *arg) {
    for (int i = 0; i < 100000; i++)
        bank_balance -= 10;
    return NULL;
}

int main(void) {
    pthread_t a, b;
    pthread_create(&a, NULL, deposit, NULL);
    pthread_create(&b, NULL, withdraw, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    printf("Final balance: %d\n", bank_balance);
    return 0;
}
