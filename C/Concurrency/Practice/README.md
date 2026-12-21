# Threads — სასწავლო ნაკრები (pthreads)

ნებისმიერი ფაილის დაკომპილირება:
```
gcc -pthread FILE.c -o prog && ./prog
```
`03_bank_no_globals`-ში `bank.c`-იც დაამატე: `gcc -pthread mutex.c bank.c -o mutex`

ყველა მაგალითი **გლობალური ცვლადების გარეშეა**: საერთო მონაცემები struct-შია და ნაკადებს მიმთითებლით გადაეცემა, როგორც გამოცდაზე მოითხოვენ.

---

## თანმიმდევრობა

### ნაბიჯი 1: საფუძვლები (`01_basics`)
- [ ] `01_hello_thread.c`: `pthread_create` + `pthread_join`
- [ ] `02_many_threads.c`: რამდენიმე ნაკადი, თითოეულს თავისი struct. რამდენჯერმე გაუშვი და ნახე, რომ თანმიმდევრობა იცვლება.

### ნაბიჯი 2: race condition და mutex (`02_race_and_mutex` + `03_bank_no_globals`)
📺 Portfolio Courses: Race Condition + Mutex ვიდეოები (უკვე ნანახი გაქვს) · Stanford Lecture 15
- [ ] `03_race_counter.c`: 4,000,000-ის ნაცვლად ნაკლები. რამდენჯერმე გაუშვი.
- [ ] `04_mutex_counter.c`: იგივე mutex-ით, ყოველთვის 4,000,000
- [ ] `03_bank_no_globals/race_condition.c`: Kevin-ის მაგალითი, struct-ით: **300**
- [ ] `03_bank_no_globals/mutex.c`: იგივე mutex-ით: **500**
- [ ] `05_tickets_buggy.c`: ბილეთები უარყოფითი ხდება
- [ ] `06_tickets_fixed.c`: შემოწმება და ცვლილება ერთი lock-ის შიგნით
- [ ] `07_tickets_deadlock.c`: დავიწყებული unlock, პროგრამა იჭედება (Ctrl+C)
- [ ] ✏️ **`06_exercises/ex1_tickets.c`**: ბილეთები ნულიდან, ნახვის გარეშე → **PASS**

### ნაბიჯი 3: condition variable (`04_condition_variables`)
📺 YouTube: „Condition variables in C“ (CodeVault)
- [ ] `withdraw_wait.c`: 400-ის გამოტანა ელოდება, სანამ საკმარისი თანხა არ იქნება
- [ ] ცდა: `while` შეცვალე `if`-ით. რა იცვლება და რატომ?
- [ ] ✏️ **`06_exercises/ex4_print_in_order_cond.c`** → **PASS**

### ნაბიჯი 4: სემაფორები (`05_semaphores`)
📺 Stanford Lecture 16
- [ ] `signal_order.c`: სემაფორი **0** = სიგნალი („შენი ჯერია“)
- [ ] `limit_atms.c`: სემაფორი **N** = ლიმიტი („მაქსიმუმ N ერთდროულად“)
- [ ] ✏️ **`06_exercises/ex2_tickets_semaphore.c`**: სემაფორი **1** = lock → **PASS**
- [ ] ✏️ **`06_exercises/ex3_print_in_order_sem.c`** → **PASS**
- [ ] ✏️ **`06_exercises/ex5_room_limit.c`** → **PASS**

### ნაბიჯი 5: LeetCode (უფასო concurrency ამოცანები)
- [ ] 1114 Print in Order (უკვე გაკეთებული გექნება ex3/ex4-ით, ატვირთე)
- [ ] 1115 Print FooBar Alternately
- [ ] 1116 Print Zero Even Odd
- [ ] 1195 Fizz Buzz Multithreaded
- [ ] 1117 Building H2O
- [ ] 1226 The Dining Philosophers

### ნაბიჯი 6: ფინალურები
- [ ] driving_permit (2023 Fx) → ice cream shop (2022) → worms (2024) → bridge (2025) → H2O (2025 Fx, ⏱ 1 სთ)

---

## სამი ინსტრუმენტი, ერთ ცხრილში

| ინსტრუმენტი | როდის |
|---|---|
| `pthread_mutex_t` | საერთო მონაცემების დაცვა (critical section) |
| `pthread_cond_t` + mutex | „დაელოდე, სანამ პირობა შესრულდება“: `while (!პირობა) wait` |
| `sem_t` = 1 | lock |
| `sem_t` = 0 | სიგნალი ერთი ნაკადიდან მეორეს |
| `sem_t` = N | მაქსიმუმ N ერთდროულად |

## წესები (ყოველ ამოხსნაზე შეამოწმე)
1. ნაკადის ფუნქცია: `void* f(void* arg)`
2. ყოველ `create`-ს `join` სჭირდება
3. ყოველ ნაკადს თავისი args struct (`&i` არასდროს)
4. `x++` / `x--` ატომური არ არის
5. შემოწმება და ცვლილება ერთი lock-ის შიგნით
6. ყოველი გამოსასვლელი გზა (`break`, `return`) unlock-ს აკეთებს
7. `pthread_cond_wait` ყოველთვის `while`-შია
8. busy waiting არ არის
9. გლობალური ცვლადები არ არის
10. **10-ჯერ გაუშვი**. ერთი გაშვება არაფერს ამტკიცებს.
