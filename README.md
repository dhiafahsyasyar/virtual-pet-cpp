# Virtual Pet - Pou Simulator

A console-based Virtual Pet game developed in C++ for a Data Structures project. Take care of virtual pets by feeding, playing, and letting them sleep.

## Main Features

1. **Add Pet** — Add multiple pets in one session. Each pet receives a unique ID and randomized initial status.
2. **View All Pets** — Display every pet and its current Hunger, Happiness, and Energy.
3. **Manage Activity** — Add activities to the queue, view pending activities, and process them in FIFO order.
4. **View Pet Activity History** — View completed activities for a selected pet.
5. **Smart Pet Care** — Find the pet that needs attention most:
   - Most Hungry Pet: lowest Hunger value (Feed).
   - Saddest Pet: lowest Happiness (Play).
   - Sleepiest Pet: lowest Energy (Sleep).
   Users can follow the recommendation or choose another pet.

## Data Structures

### Multi Linked List (Nonlinear)
The parent linked list stores Pet nodes. Each Pet node points to a child linked list containing that pet's completed activity history.

### Queue (Linear)
The activity queue uses FIFO (First In, First Out). The first activity added is the first one processed.

## Pet Status

All status values range from 0 to 100. New pets receive randomized starting values between 20 and 100.

| Activity | Effect |
|---|---|
| Feed | Hunger increases by 25 (0 = starving, 100 = full) |
| Play | Happiness increases by 20; Energy decreases by 15 |
| Sleep | Energy increases by 30 |

Status values are clamped between 0 and 100.

## Project Structure

```text
VirtualPet/
├── main.cpp
├── pet.h
├── pet.cpp
├── queue.h
├── queue.cpp
└── README.md
```

## Compile and Run

```bash
g++ -std=c++11 -Wall -Wextra main.cpp pet.cpp queue.cpp -o VirtualPet
```

Windows:
```bash
VirtualPet.exe
```

Linux/macOS:
```bash
./VirtualPet
```

## Notes

- Pet IDs must be unique positive integers.
- Status changes only when an activity is processed from the Queue.
- Completed activities are stored in the selected Pet's child list in the Multi Linked List.
- If multiple pets share the same extreme status, the first one in the parent list is recommended.
- Data is stored in memory and is not saved after the program exits.

---
**Virtual Pet - Pou Simulator** | C++ Data Structures Project
