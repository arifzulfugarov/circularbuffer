#include <stdlib.h>
#include <stdint.h>

#define MIN(a, b) ((a < b) ? a : b)

typedef struct {
  uint8_t *data;
  int capacity;
  int head;
  int tail;
  int size;
} byte_buffer_t;

byte_buffer_t *buffer_create(int capacity) {

  if (capacity <= 0) return NULL;
  byte_buffer_t *buffer = malloc(sizeof(byte_buffer_t));
  if (buffer == NULL) return NULL;

  buffer->data = malloc(capacity);
  if (buffer->data == NULL){
      free(buffer);
      return NULL;
  }

  buffer->capacity = capacity;
  buffer->head = 0;
  buffer->tail = 0;
  buffer->size = 0;

  return buffer;
}

void buffer_destroy(byte_buffer_t *buffer) {

    if (buffer == NULL) {return;}
    if (buffer->data != NULL) {
        free(buffer->data);
    }
    free(buffer);
}

int buffer_write(byte_buffer_t *buffer, const uint8_t *src, int length) {

    if (!buffer || !src || length == 0) return 0;

    int available = buffer->capacity - buffer->size;

    int to_write = (length < available) ? length : available;

  for (int i = 0; i < to_write; i++) {

      buffer->data[buffer->head] = src[i];

      buffer->head = (buffer->head + 1) % buffer->capacity;

      buffer->size++;

  }
    
  
  return to_write;
}

int buffer_read(byte_buffer_t *buffer, uint8_t *dest, int length) {

  if (!buffer || !dest || length == 0) return 0;

  int to_read = MIN(length, buffer->size);

  for (int i = 0; i < to_read; i++) {

    dest[i] = buffer->data[buffer->tail];

    buffer->tail = (buffer->tail + 1) % buffer->capacity;

    buffer->size--;
      
  }
  return to_read;
}
