# Philosophers

<p align="center">
  <img src="https://github.com/mcombeau/mcombeau/blob/main/42_badges/philosophersn.png" alt="Philosophers 42 project badge"/>
</p>

## Description

**Philosophers** is a project from the 42 school common core.  
It is an introduction to **multithreading**, **process synchronization**, and **race condition management** through the classic *Dining Philosophers Problem*.

The objective is to simulate philosophers sitting around a table, alternating between **thinking**, **eating**, and **sleeping**, while sharing forks and avoiding **deadlocks** and **data races**.

This project focuses on:
- Thread and process management
- Mutexes and semaphores
- Precise timing and synchronization
- Preventing deadlocks and starvation

---

## The Dining Philosophers Problem

- One philosopher sits between two forks
- To eat, a philosopher must hold **both forks**
- After eating, they release the forks and sleep
- If a philosopher does not eat within `time_to_die`, they die
- The simulation stops when a philosopher dies or all have eaten enough times

---

## Mandatory Part (Threads & Mutexes)

### Allowed Functions
- `pthread_create`, `pthread_join`, `pthread_mutex_*`
- `gettimeofday`, `usleep`
- `malloc`, `free`, `write`

### Key Rules
- One thread per philosopher
- Forks are protected using **mutexes**
- No data races
- No deadlocks
- Accurate timestamps

---

## Bonus Part (Processes & Semaphores)

The bonus version uses:
- **Processes instead of threads**
- **POSIX semaphores** instead of mutexes

### Key Differences
- Each philosopher is a separate process
- Forks are managed using semaphores
- A monitor process handles death detection
- Semaphores are used to:
  - Protect forks
  - Synchronize output
  - Prevent race conditions

This version demonstrates deeper understanding of **process synchronization** and **inter-process communication**.

---

## Program Arguments

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```
| Argument | Description |
|----------|-------------|
| `number_of_philosophers` | Number of philosophers (and forks) |
| `time_to_die` | Time in milliseconds before a philosopher dies if they do not eat |
| `time_to_eat` | Time in milliseconds a philosopher spends eating |
| `time_to_sleep` | Time in milliseconds a philosopher spends sleeping |
| `number_of_times_each_philosopher_must_eat` | *(Optional)* The simulation stops when all philosophers have eaten this many times |

## Compilation

Clone the repository and compile the project using `make`:

```bash
git clone <repository_url>
cd philosophers
make
```
For the bonus version:

```bash
cd philosophers_bonus
make
```
This will generate the executable philo (or philo_bonus).

## Examples

Basic execution:

```bash
./philo 5 800 200 200
```

Execution with meal limit:


```bash
./philo 4 410 200 200 5
```

Bonus version:

```bash
./philo_bonus 5 800 200 200
```

## Author

mleineku – 42 School Student

## License

This project is open-source and reusable for personal or educational purposes.
