# Philosophers

> Classic dining philosophers problem in C — introduction to threads, mutexes and deadlock prevention.

## About

**Philosophers** is a concurrent programming project from École 42, based on Dijkstra's famous [Dining Philosophers Problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem).

Philosophers sit around a table, alternating between **eating**, **thinking** and **sleeping**. To eat, a philosopher needs **two forks** (one on the left, one on the right). If a philosopher doesn't eat in time, they **die of starvation**.

The challenge: avoid **deadlocks** and **race conditions**.

## Rules

- A hungry philosopher picks up the left fork, then the right fork
- They eat, then put down the forks and sleep
- The simulation stops if a philosopher dies or if all have eaten `n` times
- No philosopher should die if it can be avoided

## Usage

```bash
./philo nb_philo time_to_die time_to_eat time_to_sleep [nb_meals]
```

| Argument | Description |
|----------|-------------|
| `nb_philo` | Number of philosophers (and forks) |
| `time_to_die` | Max time (ms) without eating before dying |
| `time_to_eat` | Duration of a meal (ms) |
| `time_to_sleep` | Duration of sleep (ms) |
| `nb_meals` | (optional) Number of meals before stopping |

### Examples

```bash
./philo 5 800 200 200        # 5 philosophers, none should die
./philo 5 800 200 200 7      # Stops when each philosopher has eaten 7 times
./philo 1 800 200 200        # 1 philosopher → inevitable death
```

## Implementation

### Mandatory — Threads + Mutexes

- Each philosopher is a **thread** (`pthread_create`)
- Each fork is protected by a **mutex** (`pthread_mutex_t`)
- A monitor thread continuously checks if any philosopher has died

```
Philosopher 1 ── fork 1 ── Philosopher 2
      │                         │
   fork 5                    fork 2
      │                         │
Philosopher 5    Philosopher 3 ── fork 3
      └──── fork 4 ─────────────┘
```

### Bonus — Processes + Semaphores

- Each philosopher is a **process** (`fork`)
- Forks are managed via **semaphores** (`sem_open`)
- A monitor process watches the philosophers

## Compilation

```bash
make        # Compiles ./philo
make bonus  # Compiles ./philo_bonus
make clean
make fclean
make re
```

## Output Format

```
timestamp_ms X has taken a fork
timestamp_ms X is eating
timestamp_ms X is sleeping
timestamp_ms X is thinking
timestamp_ms X died
```

Messages must never be interleaved or printed after a death.

## Technical Highlights

- Avoid **deadlocks** (fork acquisition order, even/odd philosophers)
- Avoid **data races** (concurrent access to shared variables)
- Timing precision with `gettimeofday()` + `usleep()`

---

*Project by **tchevall** — École 42*
