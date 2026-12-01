# 시그널(Signal)


## 1. 프로세스 강제 종료 시키기

**[EX06-01] 프로그램 동작 중 `Ctrl+C`를 입력하면 무슨 일이 발생하는가?** — `sleeping.c`

```c
int main(int argc, char **argv)
{
    ...
    printf("[%d] running %s\n", pid = getpid(), argv[0]);
    for(;;) {
        printf("[%d] sleeping 1 second\n", pid);
        sleep(1);
    }
    printf("[%d] terminated\n", pid);
    return EXIT_SUCCESS;
}
```

실행 결과

```
$ ./sleeping
[3865] running ./sleeping
[3865] sleeping 1 second
[3865] sleeping 1 second
[3865] sleeping 1 second
^C          ← ctrl+c 입력
$
```

- `Ctrl+C`를 입력하면 프로세스는 **강제 종료**된다.
- `Ctrl+C` 입력처럼 **프로세스에 전달하는 신호**를 **시그널(Signal)** 이라 한다.

> 💡 **보충**
> - `Ctrl+C`를 누르면 터미널이 포그라운드 프로세스(그룹)에 **SIGINT(2번)** 를 보낸다. SIGINT의 디폴트 동작이 `Term`(종료)이므로 프로세스가 종료된다.
> - 무한 루프 도중 종료되므로 `"[%d] terminated"` 문장은 출력되지 않는다.

---

## 2. 시그널의 디폴트 동작

주요 시그널의 디폴트 동작은 다음과 같다.

| Signal | Value | Action | Comment |
|---|---|---|---|
| SIGHUP | 1 | Term | Hangup detected on controlling terminal |
| SIGINT | 2 | Term | Interrupt from keyboard |
| SIGQUIT | 3 | Core | Quit from keyboard |
| SIGILL | 4 | Core | Illegal Instruction |
| SIGKILL | 9 | Term | Kill signal |
| SIGSEGV | 11 | Core | Invalid memory reference |
| SIGPIPE | 13 | Term | Broken pipe: write to pipe with no readers |
| SIGALRM | 14 | Term | Timer signal from alarm(2) |
| SIGTERM | 15 | Term | Termination signal |
| SIGUSR1 | 30, 10, 16 | Term | User-defined signal 1 |
| SIGUSR2 | 31, 12, 17 | Term | User-defined signal 2 |
| SIGCHLD | 20, 17, 18 | Ign | Child stopped or terminated |
| SIGCONT | 19, 18, 25 | Cont | Continue if stopped |
| SIGSTOP | 17, 19, 23 | Stop | Stop process |

**Action(디폴트 동작) 의미**
- **Term**: 프로세스 종료
- **Core**: 코어 파일을 만든 후 프로세스 종료
- **Stop**: 프로세스 정지
- **Cont**: 프로세스 재개 (프로세스가 정지된 경우에만 유효)
- **Ign**: 시그널을 무시함
- **SIGKILL과 SIGSTOP은 디폴트 동작을 바꿀 수 없고 비활성화시킬 수 없음**

**[추가 필기]**
- **SIGCHLD**: 자식이 종료될 때 자식이 부모한테 보내는 시그널
- **SIGSEGV**: 잘못된 메모리 참조 시 발생하는 시그널
- **코어 파일**: 프로세스 상태를 저장한 파일, 컴파일 시 옵션 필요, 디버깅 시 필요
- Value가 3개인 것은 장치마다 번호 차이가 존재하기 때문 → 결국 3개 중 1개
- Action은 일부를 제외하고 동작 변경이 가능

> 💡 **보충**
> - **Value가 3개인 이유**: `signal(7)`에 따르면 순서대로 **Alpha/SPARC, x86/ARM 등 대부분의 아키텍처, MIPS** 의 번호이다. 일반 PC(x86)나 ARM 리눅스에서는 **가운데 값**(SIGUSR1=10, SIGUSR2=12, SIGCHLD=17, SIGCONT=18, SIGSTOP=19)을 사용한다. 그래서 코드에서는 숫자 대신 `SIGUSR1` 같은 **매크로 이름**을 쓰는 것이 안전하다.
> - **SIGCHLD**: 자식이 종료될 때뿐 아니라 **정지(stop)되거나 재개(continue)될 때**에도 부모에게 전달된다. 디폴트 동작이 `Ign`이라 별도 처리를 하지 않으면 부모는 아무 영향을 받지 않는다.
> - **코어 파일 관련**: 코어 파일 *생성 여부*는 셸의 코어 파일 크기 제한(`ulimit -c`, 기본값이 0인 경우가 많음)으로 결정된다. 컴파일 옵션 `-g`는 코어 파일을 `gdb` 등으로 분석할 때 **소스 줄·변수 이름 같은 디버깅 정보**를 보기 위해 필요하다.
> - **변경 불가 시그널**: SIGKILL과 SIGSTOP은 핸들러 설치(catch), 블록(block), 무시(ignore)가 모두 불가능하다.

---

## 3. 시그널의 동작 규정

```c
typedef void (*sighandler_t)(int);
sighandler_t signal(int signum, sighandler_t handler);
```

| 항목 | 설명 | |
|---|---|---|
| 기능 | 시그널의 동작을 규정 | |
| 리턴 | 성공 시 이전 시그널 핸들러를, 실패 시 `SIG_ERR`을 리턴 | |
| signum | 시그널 번호를 의미 | |
| handler | `SIG_IGN` | 해당 시그널을 무시함 |
| | `SIG_DFL` | 해당 시그널의 디폴트 동작을 수행 → 디폴트 동작은 시그널마다 다름 |
| | 프로그래머가 지정한 함수 | 해당 시그널 발생 시 지정된 함수를 호출 → 이를 **시그널 핸들러**라 함 |

시그널과 관련된 매크로는 아래와 같다.

```c
#define SIG_ERR ((sighandler_t) -1)  /* Error return */
#define SIG_DFL ((sighandler_t) 0)   /* Default action */
#define SIG_IGN ((sighandler_t) 1)   /* Ignore signal */
```

> ☑ 시그널 핸들러에서 안심하고 사용할 수 있는 함수를 **Async-signal-safe 함수**라 한다 → `read()`, `open()` 등이 이러한 함수이다 → 자세한 함수 목록은 `signal-safety(7)` 참조

**[추가 필기]**
- `sighandler_t`는 `typedef`로 설정된 **함수 포인터**: 함수 주소를 저장할 수 있는 자료형

> 💡 **보충**
> - `sighandler_t`는 "**int 인자 1개를 받고 void를 리턴하는 함수**"의 주소를 저장하는 타입이다. 따라서 시그널 핸들러는 반드시 `void 함수명(int signo)` 형태로 만들어야 하며, 인자로 발생한 시그널 번호가 전달된다.
> - `printf()`는 Async-signal-safe 함수가 **아니다**(`signal-safety(7)` 목록에 없음). 수업 예제처럼 학습용으로는 쓰지만, 실제 코드에서는 핸들러 안에서 `write()` 등을 쓰거나 플래그만 세우고 처리는 메인 흐름에서 하는 방식이 권장된다.
> - `signal(2)` man page는 `signal()`의 동작이 UNIX 버전마다 달라 **이식성이 떨어지므로 `sigaction()` 사용을 권장**한다.

---

## 4. 시그널 핸들러 설치

**[EX06-02] `signal()`을 사용하여 설치한 시그널 핸들러의 동작을 예측하라** — `signal.c`

```c
void sigint_handler(int signal)
{
    printf("[%d] got signal %d\n", pid, signal);
}
int main(int argc, char **argv)
{
    sighandler_t sig_ret;
    sig_ret = signal(SIGINT, sigint_handler);   // ← (A)
    if(sig_ret == SIG_ERR) {
        printf("[%d] can't set signal handler\n", pid);
        return EXIT_FAILURE;
    }
    for(;;) {
        printf("[%d] sleeping 1 second\n", pid);
        sleep(1);
    }
    return EXIT_SUCCESS;
}
```

실행: `$ ./signal`

- A 부분을 아래와 같이 변경한 경우 결과를 예측하라
  - B: `sig_ret = signal(SIGINT, SIG_DFL);`
  - C: `sig_ret = signal(SIGINT, SIG_IGN);`

> ☑ `Ctrl+C`: **SIGINT(2번 시그널)** 발생
> ☑ `Ctrl+\`: **SIGQUIT(3번 시그널)** 발생

**[추가 필기]**
- `sleep()`, `read()`, `write()`의 경우 **Interruptible sleep**으로 되어 있을 경우 Signal 발생 시 sleep 상태가 해제된다.
- `read()`, `write()`의 경우 signal로 인해 기존 작업을 완료하지 못할 수 있으므로 **예외 코드가 필요**하다.

> 💡 **보충 — 각 경우의 예상 결과**
>
> | 경우 | `Ctrl+C` 입력 시 | 종료 방법 |
> |---|---|---|
> | A (`sigint_handler`) | `[pid] got signal 2` 출력 후 **계속 실행** | `Ctrl+\` (SIGQUIT) 또는 다른 터미널에서 `kill` |
> | B (`SIG_DFL`) | SIGINT 디폴트 동작(Term) → **즉시 종료** | `Ctrl+C` |
> | C (`SIG_IGN`) | 시그널 **무시** → 아무 변화 없이 계속 실행 | `Ctrl+\` 또는 `kill` |
>
> - `Ctrl+\`로 보내는 SIGQUIT의 디폴트 동작은 `Core`이므로, 코어 파일 크기 제한이 허용하면 코어 파일을 남기고 종료한다.
>
> 💡 **보충 — 시그널에 의한 시스템 콜 중단**
> - `sleep()`: 핸들러가 실행되어 중단되면 남은 시간을 채우지 않고 **남은 초(seconds)를 리턴**하며 즉시 돌아온다.
> - `read()`, `write()`: 데이터를 하나도 처리하기 전에 중단되면 **-1을 리턴하고 `errno`가 `EINTR`** 로 설정된다. 일부만 처리한 뒤 중단되면 **처리한 바이트 수**를 리턴한다. 따라서 `errno == EINTR`이면 다시 호출하거나, 리턴값이 요청 크기보다 작으면 나머지를 이어서 처리하는 예외 코드가 필요하다.
> - `sigaction()`에서 `SA_RESTART` 플래그를 주면 이런 시스템 콜이 자동으로 재시작된다(glibc의 `signal()`은 기본적으로 이 방식을 사용). 단, `sleep()` 계열은 재시작되지 않는다.

---

## 5. 시그널 전송 명령

**`kill` 명령은 프로세스에 시그널을 보낸다**

- 명령 형식: `kill [options] <pid> [...]`
- 사용법은 아래와 같다

| 명령 | 의미 |
|---|---|
| `kill -10 1234` | PID 1234인 프로세스에 시그널 10을 보낸다 |
| `kill -9 -1` | 접근이 허용된 모든 프로세스에 시그널 9를 보낸다 |
| `kill 1003 1005 2004` | PID 1003, 1005, 2004인 프로세스에 SIGTERM(15)을 보낸다 |
| `kill -l 2` | 시그널 2의 이름을 출력한다 |
| `kill -l` | 시그널 번호 리스트를 출력한다 |

```
# kill -l
 1) SIGHUP     2) SIGINT     3) SIGQUIT    4) SIGILL     5) SIGTRAP
 6) SIGABRT    7) SIGBUS     8) SIGFPE     9) SIGKILL   10) SIGUSR1
11) SIGSEGV   12) SIGUSR2   13) SIGPIPE   14) SIGALRM   15) SIGTERM
16) SIGSTKFLT 17) SIGCHLD   18) SIGCONT   19) SIGSTOP   20) SIGTSTP
...
```

> 💡 **보충**
> root로 `kill -9 -1`을 할 경우 모든 프로세스에 시그널 9 보내는 것 가능
> - 시그널 번호를 지정하지 않으면 기본으로 **SIGTERM(15)** 이 전송된다.
> - 번호 대신 이름도 사용 가능하다: `kill -SIGUSR1 1234`, `kill -USR1 1234`, `kill -s USR1 1234`
> - 위 `kill -l` 출력에서 SIGUSR1=10, SIGCHLD=17인 것처럼, x86/ARM 리눅스는 p.2 표의 **가운데 값**을 쓴다는 것을 확인할 수 있다.
> - `kill -9 -1`(pid = -1)은 리눅스에서 **init(PID 1)과 호출한 프로세스 자신을 제외**한 권한이 있는 모든 프로세스에 전달된다(`kill(2)`). root로 실행하면 시스템의 거의 모든 프로세스가 종료되므로 매우 위험하다.
> - 일반 사용자는 기본적으로 **자신이 소유한(같은 사용자 ID의) 프로세스**에만 시그널을 보낼 수 있다.

---

## 6. 시그널 전송 함수

```c
int kill(pid_t pid, int sig);
```

| 항목 | 설명 | |
|---|---|---|
| 기능 | 프로세스에 시그널을 보냄 → **pid 값에 따라 대상이 되는 프로세스가 결정됨** | |
| 리턴 | 성공 시 0을, 실패 시 errno 설정 후 -1을 리턴 | |
| pid | **0 초과** | PID가 pid인 프로세스 (예: 1000) |
| | **0** | 호출한 프로세스와 PGID가 같은 모든 프로세스<br>PGID(프로세스 그룹 ID)는 연관된 프로세스들을 묶어서 관리할 때 사용 |
| | **-1** | 접근이 허용된 모든 프로세스 |
| | **-1 미만** | PGID가 -pid인 모든 프로세스 |
| sig | 시그널 번호를 의미<br>sig가 0이면 시그널 전송이 이루어지지 않음 → **pid 존재 확인용**으로 사용함 | |

**[추가 필기]**
- **PGID**: 프로세스들의 GROUP ID ⇒ 프로세스들끼리 Group으로 묶일 수 있다
- pid가 **0**인 경우 같은 Group에 속해있는 프로세스에 시그널 전달
- pid가 **-1 미만**인 경우 외부에서 해당 Group에 속해있는 프로세스에 시그널 전달

> 💡 **보충**
> - **pid < -1 예시**: `kill(-1234, SIGTERM)` → PGID가 1234인 그룹의 모든 프로세스에 SIGTERM 전달. 쉘 명령으로는 `kill -TERM -1234`와 같다.
> - **sig = 0 활용**: 실제 시그널은 보내지 않고 오류 검사만 수행한다.
>   - 리턴 0 → 프로세스가 존재하고 시그널을 보낼 권한도 있음
>   - `errno == ESRCH` → 해당 프로세스(그룹)가 존재하지 않음
>   - `errno == EPERM` → 프로세스는 있지만 시그널을 보낼 권한이 없음
> - **주요 errno**: `EINVAL`(잘못된 시그널 번호), `EPERM`(권한 없음), `ESRCH`(대상 프로세스/그룹 없음)
> - 현재 프로세스의 PGID는 `getpgrp()` 또는 `getpgid(0)`으로 확인할 수 있다. 쉘에서 파이프로 연결한 명령들(`a | b | c`)은 보통 하나의 프로세스 그룹으로 묶이며, `Ctrl+C`의 SIGINT도 이 포그라운드 프로세스 그룹 전체에 전달된다.