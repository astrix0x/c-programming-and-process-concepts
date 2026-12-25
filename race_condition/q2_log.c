#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

char log_buffer[50];
int log_index = 0;

void *logger(void *arg) {
    char id = *(char *)arg;
    for (int i = 0; i < 5; i++) {
        int idx = log_index;    /* read */
        usleep(100);            /* widen the race window */
        log_buffer[idx] = id;   /* write */
        log_index = idx + 1;    /* increment */
    }
    return NULL;
}

int main(void) {
    pthread_t t[3];
    char ids[3] = {'1', '2', '3'};
    for (int i = 0; i < 3; i++)
        pthread_create(&t[i], NULL, logger, &ids[i]);
    for (int i = 0; i < 3; i++)
        pthread_join(t[i], NULL);
    printf("Log buffer: %s\n", log_buffer);
    printf("Final log_index: %d (expected 15)\n", log_index);
    return 0;
}
