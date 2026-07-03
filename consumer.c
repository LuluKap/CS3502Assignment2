#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <sys/ipc.h>
#include <sys/shm.h>

#include <fcntl.h>
#include <semaphore.h>

#include "buffer.h"

int main(int argc, char *argv[]) {
	if (argc != 3) {
		printf("Usage: ./consumer <id> <num_items>\n");
		return 1;
	}
	
	int consumer_id = atoi(argv[1]);
	int num_items = atoi(argv[2]);

	int shm_id = shmget (SHM_KEY, sizeof(shared_buffer_t), IPC_CREAT | 0666);

	if (shm_id == -1){
		perror("shmget");
		return 1;
	}

	shared_buffer_t *shared_buffer;
	shared_buffer = (shared_buffer_t *) shmat(shm_id, NULL, 0);
	
	if (shared_buffer == (void *) -1){
		perror("shmat");
		return 1;
	}

	sem_t *empty;
	sem_t *full;
	sem_t *mutex;

	empty = sem_open("/sem_empty", O_CREAT, 0644, BUFFER_SIZE);
	full = sem_open("/sem_full", O_CREAT, 0644, 0);
	mutex = sem_open("/sem_mutex", O_CREAT, 0644, 1);

	if(empty==SEM_FAILED || full == SEM_FAILED || mutex == SEM_FAILED){
		perror("sem_open");
		return 1;
	}

	for (int i = 1; i <= num_items; i++){
		sem_wait(full);
		sem_wait(mutex);

		item_t item = shared_buffer->buffer[shared_buffer->tail];
		shared_buffer->tail=(shared_buffer->tail + 1) % BUFFER_SIZE;
		shared_buffer-> count--;

		printf("Consumer %d: Consumed value %d from Producer %d\n", consumer_id, item.value, item.producer_id);

		sem_post(mutex);
		sem_post(empty);

		sleep(1);
	}
	
	shmdt(shared_buffer);

	sem_close(empty);
	sem_close(full);
	sem_close(mutex);

	return 0;
}
