# POSIX 스레드(Pthread) 정리

> 원본: 스레드 교육 자료 캡처(12장) + 필기 내용
> 📝 = 원본 필기 / 💡 = 보충

---

## 1. POSIX 스레드

리눅스는 POSIX 표준 스레드(**Pthread**)를 사용한다.

- **POSIX** (Portable Operating System Interface)
  - 서로 다른 UNIX OS의 공통 API를 정리해, 이식성 높은 응용 프로그램을 만들기 위해 IEEE가 정한 인터페이스 규격
  - 시스템 콜뿐 아니라 프로세스 환경, 파일·디렉터리, 시스템 DB, tar 포맷 등 넓은 범위를 다룸
  - 유닉스 계열 외에 윈도우에서도 지원
- **Pthread**: 병렬로 동작하는 소프트웨어 작성을 위한 표준 API
  - 리눅스, 솔라리스 등 유닉스 계열 POSIX 시스템에서 일반적으로 사용하는 라이브러리

---

## 2. 프로세스 · 스레드 · 태스크의 관계

- 스레드 = 프로세스 안에서 실행되는 **흐름의 단위**
- 프로세스는 기본 스레드 1개를 갖고, 필요하면 스레드를 추가 생성
- 같은 프로세스의 스레드는 **자원은 공유**하지만 **프로그램 카운터(PC)와 스택은 각자** 가짐 → 독립 실행 가능
- 커널은 프로세스가 아니라 **스레드 단위로 관리·스케줄링**하며, 스레드를 보통 **태스크(task)** 라고 부름

```
 프로세스 A          프로세스 B
 [기본 스레드]       [기본 스레드] [추가 스레드1] [추가 스레드2]
 ─────────────────────────────── 유저 영역 / 커널 영역
 태스크1             태스크2       태스크3        태스크4
```

📝 **필기**: 프로세스(P1000) 안의 스레드 T1, T2는 각자 스택(유저 영역/커널 영역)을 따로 갖고, 메모리는 함께 공유한다.

---

## 3. 스레드의 동작

- 한 프로세스의 스레드들은 프로세스의 **모든 자원을 공유**
  - 자원: 전역 변수, 함수, 파일 디스크립터 등
  - 공유하므로 **동기화 기법이 반드시 필요**
- 스레드들은 지정된 함수(스레드 루틴)를 **동시에** 실행

| 코드 | 실행 주체 |
|---|---|
| `void *func1(void *arg)` | 추가 스레드 1 (스레드 루틴) |
| `void *func2(void *arg)` | 추가 스레드 2 (스레드 루틴) |
| `int main(int argc, char **argv)` | **기본 스레드** (메인 루틴) |

📝 **필기**: `main()` = 메인 루틴 = 기본 스레드가 실행

---

## 4. 스레드의 장단점

📝 **필기**: P1, P2(프로세스끼리)는 IPC가 필요하지만 스레드끼리는 바로 공유 가능 → 장점 3가지에 표시

**장점**
- **자원 공유가 쉽다**: 프로세스 간에는 IPC가 필요하지만 스레드 간에는 바로 공유
- **기다리는 작업 처리가 쉽다**: 사용자 입력 대기, 네트워크 수신 대기 등은 주로 스레드로 구현
- **비용이 적다**: 생성 시 메모리·자원 할당 비용이 적고, 문맥 교환도 프로세스보다 가벼움

**단점**
- 자원을 공유하므로 동시성 문제가 생기지 않게 설계해야 함
- 디버깅이 어려운 편
- 스레드가 너무 많으면 오히려 성능 저하
- 스레드 하나의 문제가 프로세스 전체에 영향

---

## 5. 스레드 생성 — `pthread_create()`

```c
int pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                   void *(*start_routine)(void *), void *arg);
```

| 항목 | 설명 |
|---|---|
| 기능 | 새 스레드 생성 |
| 리턴 | 성공 0, 실패 시 에러 번호 |
| `thread` | 스레드 ID를 저장할 주소 (리턴 시 ID가 채워짐) |
| `attr` | 스레드 속성, 필요 없으면 `NULL` |
| `start_routine` | 스레드 루틴의 시작 함수 |
| `arg` | 시작 함수에 넘길 인자 (용도는 프로그래머가 결정), 필요 없으면 `NULL` |

> ☑ 컴파일 시 **`-pthread`** 옵션 추가 필요 (예: `gcc pthread.c -o pthread -pthread`)

---

## 6. 스레드 종료 및 대기

### `pthread_exit()`
```c
void pthread_exit(void *retval);
```
| 항목 | 설명 |
|---|---|
| 기능 | 스레드 종료 (스레드 루틴에서 호출) |
| 리턴 | 없음 |
| `retval` | 종료를 기다리는 루틴(주로 메인)에 넘길 데이터. **지역 변수 주소 불가**(종료 후 사라짐). 없으면 `NULL` |

### `pthread_join()`
```c
int pthread_join(pthread_t thread, void **retval);
```
| 항목 | 설명 |
|---|---|
| 기능 | 스레드 종료 대기 (주로 메인 루틴에서 호출) |
| 리턴 | 성공 0, 실패 시 에러 번호 |
| `thread` | 기다릴 스레드 ID |
| `retval` | `pthread_exit()`이 넘긴 데이터의 주소를 받음. 필요 없으면 `NULL` |

📝 **필기**: `pthread_exit()`으로 넘긴 값을 `pthread_join()`이 받는다.

---

## 7. 스레드 구현 — [EX07-01] `pthread.c`

```c
int g_count;                               // 전역 변수

void *thread_func(void *arg)               // 스레드 루틴의 시작 함수
{
    pid_t tid = syscall(__NR_gettid);      // 스레드 ID 읽기
    printf("[%d] thread started with arg \"%s\"\n", tid, (char *)arg);
    for (i = 0; i < 5; i++) {
        g_count++;                         // 전역 변수 변경
        printf("[%d] thread running (g_count = %d)\n", tid, g_count);
        sleep(1);
    }
    pthread_exit("Goodbye Thread");        // 스레드 종료
}

int main(int argc, char **argv)
{
    pthread_t thread_id;
    void *thread_ret;
    printf("[%d] creating thread (g_count = %d)\n", pid, g_count);
    ret = pthread_create(&thread_id, NULL, thread_func, "Hello Thread");   // 스레드 생성
    ...
    printf("[%d] waiting to join with a terminated thread\n", pid);
    ret = pthread_join(thread_id, &thread_ret);                            // 종료 대기
    ...
    printf("[%d] thread returned \"%s\" (g_count = %d)\n",
           pid, (char *)thread_ret, g_count);
    return EXIT_SUCCESS;
}
```

📝 **필기**
- `syscall(__NR_gettid)`는 현재 실행 중인 스레드의 ID를 확인할 때 사용
- 전역 변수 `g_count`는 초기값 0
- `pthread_exit("Goodbye Thread");` ≒ `return "Goodbye Thread";`
- `"Hello Thread"`는 `char *`(문자열 첫 글자 `'H'`의 주소)이며, `void *arg`로 전달됨
- `pthread_exit()`이 넘긴 문자열 주소가 `pthread_join()`의 `&thread_ret`으로 들어옴

💡 **보충**
- 문자열 리터럴은 정적 영역에 있어 스레드가 끝나도 사라지지 않으므로 `retval`로 넘겨도 안전
- glibc 2.30 이상에서는 `gettid()` 함수를 바로 쓸 수 있음

---

## 8. 스레드 종료 조건

1. 스레드 루틴에서 `pthread_exit()` 호출
2. 스레드 루틴의 시작 함수에서 `return`
3. 스레드 루틴에서 `exit()` 호출 → **프로세스가 종료**되므로 모든 스레드 종료
4. 메인 루틴 종료 → 프로세스 종료이므로 모든 스레드 종료
5. 다른 루틴(주로 메인)에서 `pthread_cancel()` 호출

📝 **필기**: `pthread_cancel()`은 스레드를 지정해서 종료할 수 있는 함수

### ❓ 질문. `pthread_exit()`와 `return`의 차이?

**답:**
- **스레드 시작 함수 안에서는 사실상 같다.** 시작 함수에서 `return`하면 그 리턴값으로 `pthread_exit()`을 호출한 것과 같이 처리된다 (`man pthread_exit`).
- **호출 위치에 따른 차이**
  - `return`은 *현재 함수*만 빠져나온다. 시작 함수가 부른 하위 함수에서 `return`하면 스레드는 계속 실행된다.
  - `pthread_exit()`은 어느 함수에서 호출하든 *그 스레드*를 바로 종료한다.
- **`main()`에서의 차이** (가장 중요)
  - `main()`에서 `return` → `exit()`과 같아서 **프로세스 전체(모든 스레드)가 종료**된다.
  - `main()`에서 `pthread_exit()` → **메인 스레드만 종료**되고 다른 스레드는 계속 실행된다. 마지막 스레드가 끝나면 프로세스가 종료된다.

#### 💡 시작 함수와 하위 함수

- **시작 함수**: `pthread_create()`의 3번째 인자로 넘긴 함수. 스레드가 가장 먼저 실행하는 함수 (EX07-01의 `thread_func`)
- **하위 함수**: 시작 함수 안에서 다시 호출하는 다른 함수

**① 하위 함수에서 `return`** → 하위 함수만 끝나고 시작 함수로 돌아감. 스레드는 계속 실행

```c
void work(void)                 // 하위 함수
{
    printf("작업 중\n");
    return;                     // work()만 빠져나감 → thread_func로 복귀
}

void *thread_func(void *arg)    // 시작 함수
{
    work();
    printf("work() 끝, 스레드는 아직 살아 있음\n");   // 실행됨
    return NULL;                // 시작 함수에서 return → 스레드 종료 (= pthread_exit(NULL))
}
```

**② 하위 함수에서 `pthread_exit()`** → 그 자리에서 **스레드 자체가 종료**. 시작 함수로 돌아가지 않으므로 남은 코드는 실행되지 않음

```c
void work(void)
{
    pthread_exit("bye");        // 여기서 스레드 종료
    printf("A\n");              // 실행 안 됨
}

void *thread_func(void *arg)
{
    work();
    printf("B\n");              // 실행 안 됨 (돌아오지 않음)
    return NULL;                // 실행 안 됨
}
```

- `pthread_exit()`에 넘긴 `"bye"`는 시작 함수의 리턴값처럼 `pthread_join()`의 `retval`로 전달됨
- 종료되는 것은 **해당 스레드 하나뿐**이고, 메인 스레드와 다른 스레드는 계속 실행됨
- 하위 함수에서 `exit()`을 호출하면 **프로세스 전체**가 끝나 모든 스레드가 함께 종료됨

| 하위 함수에서 호출 | 결과 |
|---|---|
| `return` | 하위 함수만 종료 → 시작 함수로 복귀 |
| `pthread_exit()` | 현재 스레드 종료 |
| `exit()` | 프로세스 종료 (모든 스레드 종료) |

---

## 9. 여러 개의 스레드 구현 — [EX07-02] `pthread_multi.c`

두 스레드가 같은 전역 변수 `g_count`를 동시에 증가시키는 코드 (각 스레드 인자 `arg` = 10000)

```c
void *thread_func1(void *arg)
{
    int i, temp, count = 0;
    pid_t tid = syscall(__NR_gettid);
    printf("[%d] thread1 started with arg \"%d\"\n", tid, *(int *)arg);
    for (i = 0; i < *(int *)arg; i++) {
        temp = g_count; usleep(1);
        g_count = ++temp;                  // 전역 변수와 지역 변수 변경
        count++; usleep(2);
    }
    printf("[%d] thread1 counted %d\n", tid, count);
    pthread_exit(NULL);
}
// thread_func2도 동일 구조
```

📝 **필기**
- `usleep`은 마이크로초 단위 sleep
- 두 스레드가 번갈아 실행되면서 `g_count` 메모리를 동시에 사용
- 서로 `g_count`를 사용하기 때문에 결과가 **20000이 안 나오는 현상** 발생

💡 **보충**: 한 스레드가 `temp = g_count`로 읽은 뒤 쓰기 전에 다른 스레드가 값을 바꾸면, 나중에 쓰는 쪽이 그 값을 덮어써 증가분이 사라진다 (**경쟁 조건, Race Condition**).

### ❓ 질문. `g_count = ++temp`를 `g_count++`로 바꿔도 문제가 있다. 왜?

**답:**
- `g_count++`는 한 줄이지만 **원자적(atomic) 연산이 아니다.** CPU에서는 보통 다음 3단계로 실행된다.
  1. 메모리에서 레지스터로 읽기 (load)
  2. 레지스터 값 +1 (add)
  3. 메모리에 다시 쓰기 (store)
- 이 단계 사이에서 문맥 교환이 일어나거나, 멀티코어에서 두 스레드가 동시에 실행되면 둘 다 같은 값을 읽고 +1 해서 써버린다 → **증가 하나가 사라짐 (lost update)**
- 즉 `temp`를 쓰는 코드와 구조가 같고, `usleep()`이 없어 문제가 덜 자주 보일 뿐 여전히 경쟁 조건이다.
- 해결: 뮤텍스로 보호하거나 원자적 연산(C11 `atomic_int`, GCC `__atomic_fetch_add` 등) 사용

---

## 10. 뮤텍스 (Mutex)

📝 **필기**: 임계 영역(Critical Section) = 자원을 공유하고 있는 영역

- 뮤텍스로 **상호 배제 구간**을 만든다
- 상호 배제 구간 = **한 번에 하나의 스레드만** 들어갈 수 있는 임계 영역
- 이미 한 스레드가 들어가 있으면 다른 스레드는 **sleep 하며 대기**

```c
int pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr);
int pthread_mutex_lock(pthread_mutex_t *mutex);
int pthread_mutex_unlock(pthread_mutex_t *mutex);
int pthread_mutex_destroy(pthread_mutex_t *mutex);
```

| 항목 | 설명 |
|---|---|
| `pthread_mutex_t` | 뮤텍스 변수 타입 |
| `pthread_mutex_init()` | 뮤텍스 초기화 |
| `pthread_mutex_lock()` | 뮤텍스 획득 |
| `pthread_mutex_unlock()` | 뮤텍스 반납 |
| `pthread_mutex_destroy()` | 뮤텍스 비활성화 |
| 리턴 | 성공 0, 에러 시 에러 번호 |
| `mutex` | 뮤텍스 변수의 주소 |
| `attr` | 뮤텍스 속성, `NULL`이면 기본 속성 (주로 `NULL`) |

💡 **보충**: 슬라이드의 `const pthread_mutex_attr attr`은 실제로는 `const pthread_mutexattr_t *attr`(포인터)이다. 정적 초기화 `pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;`도 가능.

---

## 11. 여러 스레드에 뮤텍스 적용 — [EX07-03] `pthread_mutex.c`

📝 **필기**: `pthread_multi.c`를 뮤텍스로 개선한 코드

```c
int g_count;
pthread_mutex_t g_mutex;                     // 뮤텍스 변수 선언

void *thread_func1(void *arg)
{
    for (i = 0; i < *(int *)arg; i++) {
        pthread_mutex_lock(&g_mutex);        // 뮤텍스 획득
        ...                                  // ← 임계 영역
        pthread_mutex_unlock(&g_mutex);      // 뮤텍스 반납
    }
}
// thread_func2도 동일

int main(int argc, char **argv)
{
    ...
    ret = pthread_mutex_init(&g_mutex, NULL); // 뮤텍스 초기화
    ...
    pthread_mutex_destroy(&g_mutex);          // 뮤텍스 제거
    return EXIT_SUCCESS;
}
```

💡 **보충**: 결과는 항상 `g_count = 20000`이 된다.

---

## 12. [EX07-04] `g_count`가 max에 이르면 스레드 종료 — `pthread_mutex2.c`

```c
void *thread_func1(void *arg)
{
    int temp, count = 0, max = *(int *)arg;
    pid_t tid = syscall(__NR_gettid);
    for (;;) {
        pthread_mutex_lock(&g_mutex);

        /* Implement code */
        if (g_count == max) {
            pthread_mutex_unlock(&g_mutex);   // ★ 반드시 반납 (필기의 파란 빈칸)
            printf("[%d] thread1 counted %d\n", tid, count);
            pthread_exit(NULL);
        }

        temp = g_count;
        usleep(1);
        g_count = ++temp;
        count++;
        pthread_mutex_unlock(&g_mutex);
        usleep(2);
    }
}
// thread_func2()도 같은 방법으로 수정
```

실행 예:
```
$ ./pthread_mutex2
[3270] thread2 counted 9998
[3269] thread1 counted 10002
[3268] all threads terminated (g_count = 20000)
```
→ 각 스레드의 카운트는 실행마다 다르지만 합계는 항상 20000

📝 **필기: 뮤텍스 반납을 잊지 말아야 하는 이유**
- 스레드 2개가 돌 때 한쪽이 뮤텍스를 반납하지 않고 끝나면, 다른 스레드는 `lock`에서 **계속 대기**한다 (교착 상태).
- 파란색 빈칸에는 **무조건 뮤텍스 반납(`pthread_mutex_unlock`) 필수**

> ➕ 슬라이드 추가 과제: 처음에는 `thread_func1()`만 카운트하고, 100이 되면 `thread_func2()`가 카운트를 시작하게 하려면?
> 💡 힌트: `thread_func2()`에서 lock 후 `g_count < 100`이면 unlock하고 다시 시도(건너뛰기). 바쁜 대기를 피하려면 조건 변수(`pthread_cond_wait`/`pthread_cond_signal`)를 사용.