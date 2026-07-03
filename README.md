# Producer Consumer Problem using Shared Memory and Semaphores

## Author

Lulu Kapita

## Course

CS3502 - Operating Systems

## Assignment

Assignment 2 - Producer Consumer Problem

---

## Description

This project implements the classical Producer Consumer (Bounded Buffer) problem using:
- Shared Memory
- Circular Buffer Design

This demonstrates synchronization between multiple processes while preventing race conditions and deadlocks.

---

## Files

### buffer.h

Contains:

- Shared data structures
- Buffer definitions
- Shared memory key definitions

---

### producer.c

Producer processes:

- Generate items
- Insert items into the shared buffer
- Wait if the buffer becomes full

---

### consumer.c

Consumer processes:

- Remove items from the shared buffer
- Process consumed items
- Wait if the buffer becomes empty

---

