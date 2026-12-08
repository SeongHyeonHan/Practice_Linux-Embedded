# 시간 처리와 지연된 작업

임베디드 리눅스 디바이스 드라이버 12과 · 라즈베리파이 5 기준 학습 문서

- 대상: 임베디드 리눅스 입문자
- 용도: 독립 학습, 실습 매뉴얼
- 범위: jiffies와 HZ, 시간 지연 함수, 커널 타이머, tasklet, workqueue
- 작성 기준 시점: 2026년 12월 8일
- 판형: A4, 여백 1.27 cm, 흑백 인쇄·컬러 인쇄·화면 열람 겸용

# 문서 보는 법

## 이 문서의 목적

이 문서는 강의용 발표 자료와 강의 노트를 독립 학습용으로 다시 쓴 것이다. 발표 자료 없이 이 문서만 읽어도 내용을 이해하고 실습을 따라 할 수 있게 구성했다. 장과 절의 순서는 발표 자료의 순서와 같다.

## 상자의 종류

실선과 회색 배경 상자는 발표 자료에 근거한 내용이다. 점선과 흰 배경 상자는 이 문서에서 추가한 내용이다.

| 표시 | 상자 모양 | 담는 내용 |
|---|---|---|
| [핵심] | 실선, 회색 배경 | 반드시 기억해야 하는 결론 |
| [주의] | 실선, 회색 배경 | 잘못 알기 쉬운 정보의 정정, 중요한 예외, 사고를 막는 주의사항 |
| [코드] [명령] | 실선, 회색 배경 | 그대로 입력하는 실행 요소. 목적, 구성 요소, 핵심 동작을 함께 적는다 |
| [보충] | 점선, 흰 배경 | 발표 자료에 없지만 이해에 필요한 설명 |
| [질문 답변] | 점선, 흰 배경 | 강의 노트와 발표 자료에 적힌 질문과 그 답 |
| [요청 반영] | 점선, 흰 배경 | 강의 노트에 적힌 설명 요청과 그 결과 |

## 표기 규칙

- 코드, 명령어, 함수 이름은 `고정폭 글꼴`로 쓴다.
- `$`로 시작하는 줄은 셸에 입력하는 명령이다. `$`는 입력하지 않는다.
- 그림 번호는 `그림 장-순번`이다. 그림은 선의 종류와 회색 농도로만 구분하므로 흑백으로 인쇄해도 내용이 같다.
- 다른 절을 가리킬 때는 `(3.2절)`처럼 절 번호를 붙인다.
- 실습은 라즈베리파이 5와 Raspberry Pi OS(64비트)를 기준으로 한다. 회로는 11과의 것을 그대로 쓴다. 이 과의 발표 자료에는 회로도가 없다.
- 커널 버전에 따라 달라지는 함수는 [주의]로 표시했다. 근거 자료와 확인하지 못한 항목은 부록 E에 모았다.

## 미리 알아야 하는 내용

이 과는 11과 「하드웨어 인터페이스와 인터럽트」의 다음 내용을 이어서 쓴다.

| 용어·함수 | 뜻 |
|---|---|
| 태스크 | 스케줄러가 관리하는 실행 단위. 프로세스, 스레드, 커널 스레드를 통틀어 부른다 |
| 프로세스 문맥 | 특정 태스크를 대신해 실행되는 커널 동작. sleep할 수 있다 |
| 인터럽트 문맥 | 인터럽트 처리 과정에서 실행되는 커널 동작. 주인인 태스크가 없으므로 sleep과 스케줄링을 할 수 없다 |
| sleep | 태스크가 CPU를 내놓고 잠드는 것. 깨워 줄 때까지 실행되지 않는다 |
| `key_isr()` | 스위치(Key)를 누르면 호출되는 인터럽트 핸들러. GPIO16의 하강 에지에 등록되어 있다 |
| `led_on()`, `led_off()` | GPIO17에 연결된 LED를 켜고 끄는 함수. 레지스터에 값을 쓰기만 하며 sleep하지 않는다 |
| `device_exit()` | 드라이버 모듈을 내릴 때 실행되는 종료 함수 |

# 장별 원본 대응표

이 표는 발표 자료의 각 장면이 이 문서의 어느 절에 반영되었는지 보여 준다. 번호는 발표 자료 파일에서의 순서이다.

| 원본 순서 | 원본 제목 | 이 문서의 위치 |
|---|---|---|
| 1 | jiffies 카운터 | 1.1~1.5절 |
| 2 | 시간 지연 (1/4) | 2.1절, 2.2절 |
| 3 | 시간 지연 (2/4) | 2.3절 |
| 4 | 시간 지연 (3/4) | 2.4절 |
| 5 | 시간 지연 (4/4) | 2.5절, 2.6절 |
| 6 | 시간 지연 구현 [EX12-01] | 2.7절 |
| 7 | 전달 사항(강의 노트), 손으로 그린 핸들러 순서 | 3.1절, 3.3절 |
| 8 | 커널 타이머 | 4.1절 |
| 9 | 커널 타이머 API | 4.2절 |
| 10 | 커널 타이머 구현 (1/2), (2/2) [EX12-02], 실행 기록 | 4.3절 |
| 11 | tasklet | 5.1절 |
| 12 | tasklet API (1/2), (2/2) | 5.2절 |
| 13 | tasklet 구현 (1/2) [EX12-03] | 5.3절 단계 1~2 |
| 14 | tasklet 구현 (2/2) | 5.3절 단계 3~5 |
| 15 | workqueue | 6.1절 |
| 16 | work item API | 6.2절 |
| 17 | global workqueue 구현 (1/2), (2/2) [EX12-04] | 6.3절 |
| 18 | 지연 work item | 6.4절 |
| 19 | 지연 global workqueue 구현 (1/2), (2/2) [EX12-05] | 6.5절 |
| 20 | local workqueue | 6.6절 |
| 21 | local workqueue 구현 (1/2), (2/2) [EX12-06] | 6.7절 |

# 목차

| 제목 | PDF 쪽 |
|---|---|
| **문서 보는 법** | 2 |
| &nbsp;&nbsp;&nbsp;이 문서의 목적 | 2 |
| &nbsp;&nbsp;&nbsp;상자의 종류 | 2 |
| &nbsp;&nbsp;&nbsp;표기 규칙 | 2 |
| &nbsp;&nbsp;&nbsp;미리 알아야 하는 내용 | 2 |
| **장별 원본 대응표** | 3 |
| **1장 jiffies와 HZ** | 5 |
| &nbsp;&nbsp;&nbsp;1.1 타이머 인터럽트와 HZ | 5 |
| &nbsp;&nbsp;&nbsp;1.2 jiffies 카운터 | 5 |
| &nbsp;&nbsp;&nbsp;1.3 jiffies 비교 매크로 | 6 |
| &nbsp;&nbsp;&nbsp;1.4 jiffies의 넘침 | 6 |
| &nbsp;&nbsp;&nbsp;1.5 HZ의 크기 | 7 |
| **2장 시간 지연** | 8 |
| &nbsp;&nbsp;&nbsp;2.1 바쁘게 기다리기 | 8 |
| &nbsp;&nbsp;&nbsp;2.2 양보하기 | 9 |
| &nbsp;&nbsp;&nbsp;2.3 이벤트 타임아웃 | 9 |
| &nbsp;&nbsp;&nbsp;2.4 스케줄 타임아웃 | 10 |
| &nbsp;&nbsp;&nbsp;2.5 delay 함수와 sleep 함수 | 11 |
| &nbsp;&nbsp;&nbsp;2.6 시간 지연 방법의 선택 | 12 |
| &nbsp;&nbsp;&nbsp;2.7 실습 [EX12-01]: 각종 시간 지연 방법 | 14 |
| **3장 지연된 작업의 개요** | 16 |
| &nbsp;&nbsp;&nbsp;3.1 작업을 뒤로 미루는 이유 | 16 |
| &nbsp;&nbsp;&nbsp;3.2 핸들러의 등록과 실행 과정 | 17 |
| &nbsp;&nbsp;&nbsp;3.3 핸들러 비교 | 19 |
| **4장 커널 타이머** | 20 |
| &nbsp;&nbsp;&nbsp;4.1 커널 타이머의 개념 | 20 |
| &nbsp;&nbsp;&nbsp;4.2 커널 타이머 API | 21 |
| &nbsp;&nbsp;&nbsp;4.3 실습 [EX12-02]: 커널 타이머로 LED ON/OFF | 22 |
| **5장 tasklet** | 25 |
| &nbsp;&nbsp;&nbsp;5.1 tasklet의 개념 | 25 |
| &nbsp;&nbsp;&nbsp;5.2 tasklet API | 26 |
| &nbsp;&nbsp;&nbsp;5.3 실습 [EX12-03]: tasklet으로 LED ON/OFF | 27 |
| &nbsp;&nbsp;&nbsp;5.4 tasklet의 현재 위상 | 29 |
| **6장 workqueue** | 30 |
| &nbsp;&nbsp;&nbsp;6.1 workqueue의 개념 | 30 |
| &nbsp;&nbsp;&nbsp;6.2 work item API | 31 |
| &nbsp;&nbsp;&nbsp;6.3 실습 [EX12-04]: global workqueue로 LED ON/OFF | 32 |
| &nbsp;&nbsp;&nbsp;6.4 지연 work item | 33 |
| &nbsp;&nbsp;&nbsp;6.5 실습 [EX12-05]: 지연 global workqueue로 LED ON/OFF | 34 |
| &nbsp;&nbsp;&nbsp;6.6 local workqueue | 36 |
| &nbsp;&nbsp;&nbsp;6.7 실습 [EX12-06]: local workqueue로 LED ON/OFF | 38 |
| **부록 A. 핵심 명령어와 공식** | 41 |
| &nbsp;&nbsp;&nbsp;A.1 명령어 | 41 |
| &nbsp;&nbsp;&nbsp;A.2 시간 공식 | 41 |
| &nbsp;&nbsp;&nbsp;A.3 시간 지연 요약 | 41 |
| &nbsp;&nbsp;&nbsp;A.4 지연된 작업 API 요약 | 41 |
| &nbsp;&nbsp;&nbsp;A.5 실습별 핵심 차이 | 42 |
| **부록 B. 질문·요청 반영 위치표** | 43 |
| **부록 C. 표기 정정 목록** | 44 |
| &nbsp;&nbsp;&nbsp;C.1 표기 정정 | 44 |
| &nbsp;&nbsp;&nbsp;C.2 내용 정정 | 44 |
| **부록 D. 용어 사전** | 45 |
| **부록 E. 근거 자료와 확인하지 못한 항목** | 46 |
| &nbsp;&nbsp;&nbsp;E.1 사실 검토 방법 | 46 |
| &nbsp;&nbsp;&nbsp;E.2 근거 자료 | 46 |
| &nbsp;&nbsp;&nbsp;E.3 확인하지 못한 항목 | 46 |

# 1장 jiffies와 HZ

이 장은 커널이 시간의 흐름을 세는 기본 단위를 다룬다. 2장 이후의 모든 지연 함수와 타이머가 이 단위를 쓴다.

## 1.1 타이머 인터럽트와 HZ

커널은 하드웨어 타이머가 일정한 간격으로 발생시키는 **타이머 인터럽트**로 시간을 센다. **HZ**는 1초 동안 타이머 인터럽트가 발생하는 횟수이다. HZ는 커널을 빌드할 때 정하는 상수이며, 실행 중에는 바뀌지 않는다. 흔히 쓰는 값은 100, 250, 300, 1000이다.

타이머 인터럽트 사이의 간격은 1/HZ초이다. 이 간격을 틱(tick)이라고 부른다.

![그림 1-1. 타이머 인터럽트와 jiffies의 관계. 타이머 인터럽트가 한 번 발생할 때마다 jiffies가 1 증가한다.](figures/fig-1-1.svg)

## 1.2 jiffies 카운터

**jiffies**는 타이머 인터럽트가 발생할 때마다 1씩 증가하는 카운터이다.

> **[코드]** 목적: jiffies 변수의 선언을 보인다. `volatile`은 이 변수가 인터럽트에 의해 언제든 바뀔 수 있으므로 매번 메모리에서 다시 읽으라는 지정자이다.
>
> ```c
> unsigned long volatile jiffies;
> ```

jiffies는 1초에 HZ만큼 증가한다. 예를 들어 HZ가 1000이면 jiffies는 1초에 1000 증가한다. 이 성질에서 두 가지 공식이 나온다.

> **[핵심]** 현재 jiffies의 값이 j일 때, n초 후의 jiffies 값은 j + n × HZ이다.
>
> jiffies가 j1에서 j2로 바뀌는 동안 흐른 시간은 (j2 − j1) ÷ HZ초이다.

따라서 코드에서 `HZ`는 "1초", `HZ/2`는 "0.5초"를 jiffies 단위로 나타낸 값이다.

> **[주의]** jiffies가 부팅 시 0으로 초기화된다고 설명하는 경우가 있다. 실제 커널에서 초깃값은 0이 아니다. 커널은 32비트 jiffies가 부팅 5분 뒤에 넘치도록 초깃값을 `-300*HZ`에 해당하는 값(`INITIAL_JIFFIES`)으로 둔다. jiffies 넘침을 잘못 처리하는 코드를 일찍 찾아내기 위한 설계이다(부록 E의 자료 1).
>
> 그래서 jiffies의 값 자체를 "부팅 후 흐른 시간"으로 읽으면 안 된다. 두 시점의 차이만 의미가 있다. 위의 두 공식은 차이만 쓰므로 초깃값과 무관하게 성립한다.

> **[보충]** 밀리초를 jiffies로 바꿀 때는 `msecs_to_jiffies()`를 쓰면 HZ 값에 따른 나눗셈 오차를 피할 수 있다. 예를 들어 0.3초는 `msecs_to_jiffies(300)`이다. 반대 방향은 `jiffies_to_msecs()`이다.

## 1.3 jiffies 비교 매크로

두 jiffies 값의 앞뒤를 비교할 때는 다음 매크로를 쓴다.

> **[코드]** 목적: 두 jiffies 값 `a`와 `b` 중 어느 쪽이 나중 시각인지 판정한다.
>
> ```c
> int time_after(unsigned long a, unsigned long b);
> int time_before(unsigned long a, unsigned long b);
> int time_after_eq(unsigned long a, unsigned long b);
> int time_before_eq(unsigned long a, unsigned long b);
> ```

| 매크로 | 리턴값 | 뜻 |
|---|---|---|
| `time_after(a, b)` | a > b이면 1, 아니면 0 | a가 b보다 나중 시각인가 |
| `time_before(a, b)` | a < b이면 1, 아니면 0 | a가 b보다 이전 시각인가 |
| `time_after_eq(a, b)` | a >= b이면 1, 아니면 0 | a가 b와 같거나 나중 시각인가 |
| `time_before_eq(a, b)` | a <= b이면 1, 아니면 0 | a가 b와 같거나 이전 시각인가 |

> **[보충]** `a > b`처럼 직접 비교하지 않고 매크로를 쓰는 이유는 넘침(overflow) 때문이다. jiffies가 최댓값을 지나 0 근처로 돌아가면 나중 시각의 값이 더 작아진다. 직접 비교하면 앞뒤가 뒤바뀐다.
>
> 매크로는 두 값의 차이를 부호 있는 수로 해석해서 판정한다. 두 시각의 간격이 카운터 범위의 절반보다 작으면 넘침이 일어나도 결과가 옳다. 32비트에서 HZ가 1000일 때 절반은 약 24.8일이다.

## 1.4 jiffies의 넘침

jiffies는 `unsigned long`이다. 이 자료형의 크기는 32비트 시스템에서 32비트, 64비트 시스템에서 64비트이다. 라즈베리파이 5의 64비트 커널에서 jiffies는 64비트이다.

| HZ | 32비트 jiffies가 한 바퀴 도는 시간 | 64비트 jiffies가 한 바퀴 도는 시간 |
|---|---|---|
| 100 | 약 497일 | 약 58억 년 |
| 250 | 약 199일 | 약 23억 년 |
| 1000 | 약 49.7일 | 약 5억 8천만 년 |

계산식은 2^32 ÷ HZ초, 2^64 ÷ HZ초이다.

> **[주의]** 64비트 jiffies가 "약 3천만 년 후"에 넘친다는 수치는 맞지 않는다. HZ가 1000일 때 2^64 ÷ 1000초는 약 5억 8천만 년이다(부록 E의 자료 2). 결론은 같다. 64비트 시스템에서는 jiffies 넘침을 걱정할 필요가 없다.
>
> 그래도 비교에는 1.3절의 매크로를 쓴다. 같은 드라이버 코드가 32비트 시스템에서도 쓰일 수 있기 때문이다.

## 1.5 HZ의 크기

> **[질문 답변]** 질문: HZ가 크면 더 정밀하니까 항상 좋은 것일까? HZ가 높으면 인터럽트가 더 자주 발생하여 오버헤드가 생기는가?
>
> 항상 좋은 것은 아니다. HZ가 크면 타이머 인터럽트가 그만큼 자주 발생한다. 인터럽트가 발생할 때마다 CPU는 하던 일을 멈추고 처리 코드를 실행한다. 이 비용이 오버헤드이다.
>
> | 구분 | HZ가 클 때 | HZ가 작을 때 |
> |---|---|---|
> | 시간 해상도 | 높다. HZ 1000이면 1 ms 단위 | 낮다. HZ 100이면 10 ms 단위 |
> | jiffies 기반 지연의 오차 | 작다 | 크다 |
> | 타이머 인터럽트 처리 비용 | 크다 | 작다 |
> | 소비 전력 | CPU가 자주 깨어나므로 불리하다 | 유리하다 |
> | 어울리는 시스템 | 반응 속도가 중요한 시스템 | 처리량이나 전력이 중요한 시스템 |
>
> 그래서 HZ는 시스템의 용도와 CPU 성능에 맞춰 정한다. CPU가 느린 시스템에서 HZ를 높이면 인터럽트 처리에 드는 시간의 비율이 커진다.

> **[보충]** 현재 커널에서는 HZ를 높이지 않고도 정밀한 시간을 얻을 수 있다. jiffies와 별도로, 하드웨어 타이머를 직접 쓰는 고해상도 타이머(hrtimer)가 있기 때문이다. 2.5절의 `usleep_range()`가 이 타이머를 쓴다.
>
> 사용 중인 커널의 HZ는 드라이버에서 `printk("HZ = %d\n", HZ);`로 출력해 확인하는 방법이 가장 확실하다. 커널 설정 파일에서는 `CONFIG_HZ` 항목이다.
>
> ```
> $ sudo modprobe configs
> $ zcat /proc/config.gz | grep "CONFIG_HZ="
> ```
>
> `getconf CLK_TCK` 명령이 출력하는 100은 커널의 HZ가 아니다. 응용 프로그램에 보여 주는 별도의 고정값이다.

# 2장 시간 지연

이 장은 커널 코드가 일정 시간을 기다리는 여러 방법을 다룬다. 방법마다 기다리는 동안 CPU를 쓰는지, 어느 문맥에서 쓸 수 있는지가 다르다.

지연 방법은 기다리는 방식에 따라 세 가지로 나뉜다.

| 방식 | 기다리는 동안 | 쓸 수 있는 문맥 | 해당 절 |
|---|---|---|---|
| 바쁘게 기다리기(busy waiting) | CPU를 계속 쓰면서 시간이 지나기를 확인한다 | 프로세스 문맥, 인터럽트 문맥 | 2.1절, 2.5절 |
| 양보하기 | 다른 태스크에 CPU를 넘겼다가 돌아와서 확인한다 | 프로세스 문맥 | 2.2절 |
| sleep | 태스크가 잠들고, 시간이 되면 커널이 깨운다 | 프로세스 문맥 | 2.3~2.5절 |

![그림 2-1. 1초를 기다리는 세 가지 방식의 CPU 사용 비교.](./12.시간처리와%20지연된작업/figures/fig-2-1.svg)

## 2.1 바쁘게 기다리기

> **[코드]** 목적: 1초 동안 시간을 지연한다.
>
> 핵심 동작: 목표 시각 `t1`을 1초 뒤로 정한다. 현재 jiffies가 `t1`보다 이전인 동안 `while` 문을 반복한다.
>
> ```c
> t1 = jiffies + HZ;
> while (time_before(jiffies, t1)) cpu_relax();
> ```

| 특징 | 설명 |
|---|---|
| `cpu_relax()` | 아키텍처마다 구현이 다르다. 대부분 실질적인 일을 하지 않는다 |
| 정확도 | 선점이 일어나지 않는 상태라면 지연 시간이 정확하다 |
| 성능 | `while` 문을 돌면서 시간을 보내므로 성능이 심각하게 떨어진다 |

> **[보충]** `cpu_relax()`는 다른 태스크에 CPU를 넘기지 않는다. "지금 반복 대기 중"이라고 CPU에 알리는 힌트 명령을 실행할 뿐이다. 따라서 이 반복문은 1초 동안 CPU 코어 하나를 온전히 차지한다.

> **[주의]** 이 반복문을 인터럽트가 비활성화된 상태에서 쓰면 끝나지 않을 수 있다. jiffies는 타이머 인터럽트가 처리되어야 증가한다(1.2절). 인터럽트를 막은 CPU가 jiffies를 갱신하는 역할을 맡고 있다면 jiffies가 멈춘다. 그러면 `time_before()`가 계속 참이 된다.
>
> 인터럽트가 비활성화된 구간에서 지연이 필요하면 jiffies에 의존하지 않는 `mdelay()` 계열을 쓴다(2.5절).

## 2.2 양보하기

> **[코드]** 목적: 다른 태스크에 CPU를 양보하면서 1초 동안 시간을 지연한다.
>
> 핵심 동작: 목표 시각이 되기 전에는 `schedule()`을 호출한다. `schedule()`은 스케줄러를 호출해 다른 태스크를 실행하게 한다.
>
> ```c
> t1 = jiffies + HZ;
> while (time_before(jiffies, t1)) schedule();
> ```

| 특징 | 설명 |
|---|---|
| 성능 | 기다리는 동안 다른 태스크에 CPU를 양보하므로 성능 저하가 작다 |
| 정확도 | 지연 시간이 정확하지 않다. 다른 태스크가 바쁘게 돌고 있으면 오차가 더 커진다 |

> **[주의]** `schedule()` 호출을 "나를 선점해 달라"는 뜻으로 이해하면 용어가 맞지 않는다. 선점은 태스크의 뜻과 무관하게 커널이 CPU를 빼앗는 것이다. `schedule()`을 스스로 호출하는 것은 자발적인 양보이다.

> **[보충]** 이 코드에서 태스크는 잠들지 않는다. 실행 가능한 상태로 남는다. 실행할 다른 태스크가 없으면 `schedule()`은 곧바로 돌아오고, 반복문은 바쁘게 기다리기와 같아진다. 그래서 이 방법도 지연 목적으로는 권장하지 않는다. 지연에는 2.3~2.5절의 sleep 방식을 쓴다.
>
> `schedule()`은 스케줄링을 하는 함수이므로 인터럽트 문맥에서는 쓸 수 없다.

## 2.3 이벤트 타임아웃

이벤트 타임아웃은 "조건이 참이 되거나, 제한 시간이 지날 때까지" sleep하는 방법이다. 태스크는 **대기 큐(wait queue)**에 들어가 잠든다. 대기 큐는 어떤 사건을 기다리며 잠든 태스크들을 모아 두는 목록이다.

sleep 상태는 두 가지이다.

| sleep 상태 | 상수 | 시그널을 받으면 |
|---|---|---|
| uninterruptible | `TASK_UNINTERRUPTIBLE` | 깨어나지 않는다 |
| interruptible | `TASK_INTERRUPTIBLE` | 깨어난다. 응용 프로그램을 강제 종료하는 시그널에 반응할 수 있다 |

> **[코드]** 목적: 조건 `condition`이 참이 되거나 `timeout`(jiffies 단위)이 지날 때까지 대기 큐 `wq`에서 sleep한다.
>
> ```c
> long wait_event_timeout(
>         wait_queue_head_t wq, condition, long timeout);
>
> long wait_event_interruptible_timeout(
>         wait_queue_head_t wq, condition, long timeout);
> ```

| 매크로 | sleep 상태 | 리턴값 |
|---|---|---|
| `wait_event_timeout()` | uninterruptible | 제한 시간이 다 지났으면 0, 그 전에 조건이 참이 되어 깨어났으면 남아 있는 jiffies 개수 |
| `wait_event_interruptible_timeout()` | interruptible | 위와 같다. 시그널 때문에 깨어났으면 음수(`-ERESTARTSYS`) |

두 매크로는 제한 시간 외의 원인으로도 깨어난다. 다른 코드가 같은 대기 큐에 `wake_up()`을 호출하고 그때 `condition`이 참이면 제한 시간 전에 깨어난다.

> **[코드]** 목적: 이벤트 타임아웃을 써서 1초 동안 시간을 지연한다.
>
> 핵심 동작: 조건에 0을 넣는다. 0은 항상 거짓이므로 조건으로는 깨어나지 않는다. 제한 시간 `HZ`(1초)가 지나야 깨어난다.
>
> ```c
> /* uninterruptible */
> wait_queue_head_t wait;
> init_waitqueue_head(&wait);
> wait_event_timeout(wait, 0, HZ);
>
> /* interruptible */
> wait_queue_head_t wait;
> init_waitqueue_head(&wait);
> wait_event_interruptible_timeout(wait, 0, HZ);
> ```

`init_waitqueue_head()`는 대기 큐를 초기화한다. 대기 큐는 쓰기 전에 반드시 초기화해야 한다.

> **[보충]** 두 매크로의 첫 인자에는 대기 큐 변수의 주소가 아니라 변수 이름을 그대로 넘긴다. `init_waitqueue_head()`에는 주소(`&wait`)를 넘긴다. 형태가 다르므로 주의한다.

## 2.4 스케줄 타임아웃

> **[코드]** 목적: 정해진 시간 동안 sleep한다. `timeout`은 jiffies 단위이다.
>
> ```c
> signed long schedule_timeout(signed long timeout);
> ```

`schedule_timeout()`은 sleep 상태로 있다가 `timeout`이 지나면 깨어난다. 리턴값은 남아 있는 jiffies 개수이다. 제한 시간을 다 채웠으면 0이다.

sleep 상태는 `schedule_timeout()`을 호출하기 전에 `set_current_state()`로 정한다.

> **[코드]** 목적: 스케줄 타임아웃을 써서 1초 동안 시간을 지연한다.
>
> ```c
> /* interruptible */
> set_current_state(TASK_INTERRUPTIBLE);
> schedule_timeout(HZ);
>
> /* uninterruptible */
> set_current_state(TASK_UNINTERRUPTIBLE);
> schedule_timeout(HZ);
> ```

> **[주의]** `set_current_state()`를 빠뜨리면 지연이 일어나지 않는다. 태스크의 상태가 실행 가능 상태로 남아 있어서, 스케줄러가 이 태스크를 재우지 않고 곧 다시 실행하기 때문이다.

> **[보충]** 두 줄을 하나로 묶은 함수도 있다. `schedule_timeout_interruptible(HZ)`와 `schedule_timeout_uninterruptible(HZ)`이다. 상태 설정을 빠뜨릴 일이 없으므로 이쪽이 안전하다.
>
> 2.3절의 이벤트 타임아웃과의 차이는 조건의 유무이다. 스케줄 타임아웃은 대기 큐와 조건 없이 시간만 기다린다.

## 2.5 delay 함수와 sleep 함수

커널은 지연 전용 함수를 두 계열로 제공한다.

### delay 계열

**delay** 계열은 busy waiting 방식으로 동작한다. 주로 S/W 반복문이나 H/W 카운터를 사용한다.

> **[코드]** 목적: CPU를 쓰면서 지정한 시간만큼 지연한다.
>
> ```c
> void ndelay(unsigned long nsecs);
> void udelay(unsigned long usecs);
> void mdelay(unsigned long msecs);
> ```

| 함수 | 지연 단위 |
|---|---|
| `ndelay()` | 나노초 |
| `udelay()` | 마이크로초 |
| `mdelay()` | 밀리초 |

선점과 인터럽트가 비활성화된 상태라면 지연 시간이 정확하다. 그 외에는 지연 시간이 더 길어질 수 있다. 도중에 다른 태스크나 인터럽트 핸들러가 끼어든 시간만큼 늘어나기 때문이다. 지연하는 동안 CPU 자원을 계속 사용한다.

### sleep 계열

**sleep** 계열은 interruptible 또는 uninterruptible sleep 방식으로 동작한다. 함수마다 구현 방법이 다르다.

> **[코드]** 목적: 태스크를 재워서 지정한 시간만큼 지연한다.
>
> ```c
> void ssleep(unsigned int seconds);
> void msleep(unsigned int msecs);
> unsigned long msleep_interruptible(unsigned int msecs);
> void usleep_range(unsigned long min, unsigned long max);
> ```

| 함수 | 지연 단위 | sleep 상태 |
|---|---|---|
| `ssleep()` | 초 | uninterruptible |
| `msleep()` | 밀리초 | uninterruptible |
| `msleep_interruptible()` | 밀리초 | interruptible. 시그널로 일찍 깨어나면 남은 밀리초를 리턴한다 |
| `usleep_range()` | 마이크로초. `min` 이상 `max` 이하 | uninterruptible |

> **[핵심]** 정확한 지연 시간이 꼭 필요하지 않다면 가급적 delay 대신 sleep을 쓴다. delay는 기다리는 동안 CPU를 차지하고, sleep은 CPU를 다른 태스크에 내준다.

| 구분 | delay 계열 | sleep 계열 |
|---|---|---|
| 방식 | busy waiting | sleep |
| 기다리는 동안 CPU | 계속 사용한다 | 다른 태스크가 사용한다 |
| 인터럽트 문맥에서 사용 | 가능 | 불가 |
| 짧은 지연의 정밀도 | 높다 | 낮다. 깨어나는 시점이 늦어질 수 있다 |
| 긴 지연 | 부적합. 그동안 CPU 하나가 묶인다 | 적합 |

> **[보충]** `msleep()`은 jiffies 기반 타이머로 구현되어 있어 짧은 지연이 부정확하다. 커널 문서는 1~20 ms 범위의 `msleep()`이 요청보다 길게 잠들 수 있다고 설명한다(부록 E의 자료 3). 이 범위에는 고해상도 타이머를 쓰는 `usleep_range()`를 쓴다.
>
> `usleep_range()`가 범위를 받는 이유는 깨어나는 시점에 여유를 주기 위해서이다. 커널은 이 여유 안에서 다른 타이머와 깨어나는 시점을 맞춰 CPU를 깨우는 횟수를 줄인다.
>
> 커널 문서는 delay 계열 중 `udelay()`를 기본으로 권장한다. `ndelay()` 수준의 정밀도는 장치에 따라 실제로 나오지 않을 수 있다. `mdelay()`는 가능하면 `msleep()`을 쓸 수 있는 구조로 바꾸라고 권한다. 지연 길이에 맞는 방식을 자동으로 골라 주는 `fsleep()`도 있다.

## 2.6 시간 지연 방법의 선택

> **[요청 반영]** 요청: 시간 지연 함수별로 언제 쓰면 좋은지와 그 이유를 표로 정리할 것. 그림 2-2와 그 아래의 표가 그 결과이다.

![그림 2-2. 시간 지연 방법의 선택 순서.](figures/fig-2-2.svg)

| 방법 | 방식 | 인터럽트 문맥 | 언제 쓰는가 | 이유 |
|---|---|---|---|---|
| `while` + `cpu_relax()` | busy waiting | 가능(조건부) | 학습용. 실무에서는 거의 쓰지 않는다 | CPU를 독점한다. 인터럽트가 비활성화되어 있으면 끝나지 않을 수 있다(2.1절) |
| `while` + `schedule()` | 양보 | 불가 | 학습용. 실무에서는 거의 쓰지 않는다 | 지연이 부정확하고, 다른 태스크가 없으면 CPU를 계속 쓴다(2.2절) |
| `wait_event_timeout()` | sleep | 불가 | 어떤 사건을 기다리되 제한 시간을 둘 때. 예: 장치의 응답을 최대 1초 기다린다 | 사건이 일어나면 즉시 깨어나고, 일어나지 않아도 제한 시간 뒤에 깨어난다 |
| `wait_event_interruptible_timeout()` | sleep | 불가 | 위와 같되, 응용 프로그램의 요청을 처리하는 중이라 시그널로 중단할 수 있어야 할 때 | 사용자가 프로그램을 종료하려 할 때 기다림을 끝낼 수 있다 |
| `schedule_timeout()` | sleep | 불가 | jiffies 단위로 시간만 기다릴 때 | 대기 큐 없이 간단하다. 상태 설정을 빠뜨리면 지연되지 않는다 |
| `ndelay()`, `udelay()` | busy waiting | 가능 | 수 마이크로초 이하의 아주 짧은 지연. 인터럽트 문맥에서의 짧은 지연 | sleep으로 전환하는 비용이 지연 자체보다 크다. 인터럽트 문맥에서는 sleep할 수 없다 |
| `mdelay()` | busy waiting | 가능 | 인터럽트 문맥에서 밀리초 단위 지연이 불가피할 때 | sleep할 수 없는 문맥에서 쓸 수 있는 유일한 계열이다. 길게 쓰면 시스템 전체가 느려진다 |
| `usleep_range()` | sleep | 불가 | 프로세스 문맥에서 약 10 µs~20 ms의 지연 | 고해상도 타이머를 써서 짧은 지연도 정밀하다 |
| `msleep()`, `ssleep()` | sleep | 불가 | 프로세스 문맥에서 20 ms 이상의 지연. 가장 일반적인 선택 | CPU를 쓰지 않는다. 정밀도는 낮지만 긴 지연에서는 문제가 되지 않는다 |
| `msleep_interruptible()` | sleep | 불가 | 긴 지연을 시그널로 중단할 수 있어야 할 때 | 시그널을 받으면 일찍 깨어난다 |

## 2.7 실습 [EX12-01]: 각종 시간 지연 방법

과제: 여러 가지 시간 지연 방법을 드라이버 코드에 넣어 동작을 확인한다. 아래 여덟 가지는 모두 1초를 지연한다.

> **[코드]** 목적: 2.1~2.5절의 지연 방법을 차례로 실행한다.
>
> 구성 요소: `t1`은 목표 시각을 담는 변수, `wait`는 대기 큐이다.
>
> ```c
> unsigned long t1;
> wait_queue_head_t wait;
>
> /* ① 바쁘게 기다리기 */
> t1 = jiffies + HZ;
> while (time_before(jiffies, t1)) cpu_relax();
>
> /* ② 양보하기 */
> t1 = jiffies + HZ;
> while (time_before(jiffies, t1)) schedule();
>
> /* ③ uninterruptible 이벤트 타임아웃 */
> init_waitqueue_head(&wait);
> wait_event_timeout(wait, 0, HZ);
>
> /* ④ interruptible 이벤트 타임아웃 */
> init_waitqueue_head(&wait);
> wait_event_interruptible_timeout(wait, 0, HZ);
>
> /* ⑤ 스케줄 타임아웃 (interruptible) */
> set_current_state(TASK_INTERRUPTIBLE);
> schedule_timeout(HZ);
>
> /* ⑥ 스케줄 타임아웃 (uninterruptible) */
> set_current_state(TASK_UNINTERRUPTIBLE);
> schedule_timeout(HZ);
>
> /* ⑦ delay 함수 */
> mdelay(1000);
>
> /* ⑧ sleep 함수 */
> msleep(1000);
> ```

| 번호 | 방식 | 인터럽트 핸들러에서 사용 | 설명 |
|---|---|---|---|
| ① | busy waiting | 가능(조건부) | 2.1절 |
| ② | 양보 | 불가 | 2.2절 |
| ③, ④ | sleep | 불가 | 2.3절 |
| ⑤, ⑥ | sleep | 불가 | 2.4절 |
| ⑦ | busy waiting | 가능 | 2.5절 |
| ⑧ | sleep | 불가 | 2.5절 |

> **[핵심]** ①과 ⑦은 인터럽트 핸들러에서 쓸 수 있다. busy waiting 방식이어서 sleep도 스케줄링도 하지 않기 때문이다. 나머지는 프로세스 문맥에서만 쓸 수 있다.

> **[주의]** 인터럽트 핸들러는 하드웨어 인터럽트가 비활성화된 상태에서 실행된다. 이 상태에서 ①은 끝나지 않을 수 있다(2.1절). 인터럽트 핸들러에서 지연이 꼭 필요하면 ⑦의 delay 계열을 쓴다. 그 경우에도 지연은 가능한 한 짧게 한다. 긴 지연이 필요한 일은 3장 이후의 방법으로 뒤로 미룬다.

> **[보충]** 이 코드에 필요한 헤더 파일은 다음과 같다.
>
> ```c
> #include <linux/jiffies.h>   /* jiffies, HZ, time_before() */
> #include <linux/sched.h>     /* schedule(), schedule_timeout() */
> #include <linux/wait.h>      /* 대기 큐 */
> #include <linux/delay.h>     /* mdelay(), msleep() */
> ```
>
> 방법별 차이는 지연 중에 다른 터미널에서 `top` 명령을 실행해 보면 확인할 수 있다. ①과 ⑦에서는 CPU 사용률이 올라가고, ③~⑥과 ⑧에서는 올라가지 않는다.

# 3장 지연된 작업의 개요

이 장은 4~6장에서 다루는 세 가지 구조를 한눈에 비교한다. 세 구조는 모두 "지금 하지 않고 나중에 실행할 함수를 커널에 맡기는" 방법이다. 맡긴 함수를 핸들러라고 부른다.

## 3.1 작업을 뒤로 미루는 이유

인터럽트 핸들러는 하드웨어 인터럽트가 비활성화된 상태에서 실행된다. 핸들러가 오래 걸리면 그동안 다른 인터럽트의 처리가 밀린다. 그래서 인터럽트 핸들러는 급한 일만 하고 빨리 끝내야 한다. 급하지 않은 일과 오래 걸리는 일은 뒤로 미룬다.

일을 넘길 때는 급한 정도에 따라 넘길 곳을 고른다.

> **[핵심]** 가장 급한 일은 인터럽트 핸들러에서, 그다음으로 급한 일은 tasklet 핸들러에서, 여유 있는 일은 work 핸들러에서 처리한다.

![그림 3-1. 핸들러의 급한 정도와 일을 넘기는 방향.](figures/fig-3-1.svg)

![그림 3-2. 인터럽트 발생 뒤 각 핸들러가 실행되는 시점.](figures/fig-3-2.svg)

> **[보충]** 타이머 핸들러와 tasklet 핸들러는 softirq라는 구조 안에서 실행된다. softirq는 인터럽트 핸들러가 끝난 직후에, 하드웨어 인터럽트를 다시 허용한 상태로 커널이 실행하는 처리 단계이다. 인터럽트 핸들러보다는 덜 급하지만 태스크보다는 먼저 실행된다. 태스크가 아니므로 인터럽트 문맥에 속한다.

## 3.2 핸들러의 등록과 실행 과정

핸들러는 만들어 두는 것만으로는 실행되지 않는다. 드라이버가 핸들러를 커널에 등록해야 커널이 그 핸들러를 호출할 수 있다. 드라이버 코드에는 핸들러를 직접 호출하는 문장이 없다.

> **[핵심]** 모든 핸들러는 등록하고 사용해야 한다. 등록은 "이 구조체에 연결된 이 함수를 호출해 달라"고 커널에 알리는 일이다.

등록부터 실행까지는 네 단계로 진행된다. ①, ②, ④는 드라이버가 함수를 호출해서 수행한다. ③은 커널이 수행한다.

| 단계 | 하는 일 | 시점 |
|---|---|---|
| ① 준비(등록) | 구조체를 만들고 핸들러 함수를 연결한다 | 드라이버 초기화 때 한 번 |
| ② 예약 | 핸들러의 실행을 커널에 요청한다. 요청만 하고 바로 리턴한다 | 실행이 필요할 때마다. 주로 인터럽트 핸들러 안에서 |
| ③ 실행 | 커널이 핸들러를 호출한다 | 구조마다 다르다(아래 표) |
| ④ 정리 | 예약을 취소하고, 실행 중인 핸들러가 끝나기를 기다린다 | 드라이버 종료 때 한 번 |

![그림 3-3. 핸들러의 등록부터 실행, 정리까지의 과정. 음영 열은 커널이 수행하는 단계이다. 비교를 위해 인터럽트 핸들러를 첫 줄에 넣었다.](figures/fig-3-3.svg)

구조별 함수는 다음과 같다. 각 함수는 4장(커널 타이머), 5장(tasklet), 6장(workqueue)에서 설명한다. ④ 정리에 쓰는 함수는 그림 3-3과 부록 A.4에 있다.

| 구조 | ① 준비(등록) | ② 예약 | ③ 커널이 핸들러를 호출하는 시점 |
|---|---|---|---|
| 커널 타이머 | `timer_setup()`, `DEFINE_TIMER()` | `add_timer()`, `mod_timer()` | jiffies가 `expires`에 도달한 뒤 |
| tasklet | `DECLARE_TASKLET()`, `tasklet_setup()` | `tasklet_schedule()` | 예약한 뒤 가급적 빨리 |
| work item | `DECLARE_WORK()`, `INIT_WORK()` | `schedule_work()` | worker가 큐에서 꺼낼 때 |
| 지연 work item | `DECLARE_DELAYED_WORK()`, `INIT_DELAYED_WORK()` | `schedule_delayed_work()` | `delay`가 지난 뒤 worker가 꺼낼 때 |
| local workqueue | 큐 생성 함수와 `DECLARE_WORK()` | `queue_work()` | worker가 큐에서 꺼낼 때 |

> **[보충]** 인터럽트 핸들러는 ①과 ②의 주체가 다르다. 드라이버는 `request_irq()`로 등록만 한다. 예약에 해당하는 일은 하드웨어가 인터럽트를 발생시키는 것이다. 나머지 핸들러는 드라이버가 ②의 예약 함수를 호출해야만 실행된다.
>
> 한 번 준비한 구조체는 ②를 여러 번 반복해 다시 쓸 수 있다. 타이머는 핸들러 안에서 `mod_timer()`로 자기 자신을 다시 예약해 주기 동작을 만든다(4.3절).

<div class="pagebreak"></div>

## 3.3 핸들러 비교

> **[요청 반영]** 요청: 각 핸들러를 설명하기 전에, 핸들러마다 장점과 단점, 언제 쓰면 좋은지, 적절한 예를 한 면의 표로 정리할 것. 아래 표가 그 결과이다.

| 구분 | 타이머 핸들러 | tasklet 핸들러 | work 핸들러 (global workqueue) | work 핸들러 (local workqueue) |
|---|---|---|---|---|
| 해당 장 | 4장 | 5장 | 6.2~6.5절 | 6.6~6.7절 |
| 실행 시점 | 지정한 시각(jiffies) 이후 | 예약한 뒤 가급적 빨리 | worker가 꺼내 실행할 때. 지연 work item은 지정한 시간 뒤 | 왼쪽과 같다 |
| 문맥 | 인터럽트 문맥 | 인터럽트 문맥 | 프로세스 문맥 | 프로세스 문맥 |
| sleep | 불가 | 불가 | 가능 | 가능 |
| 실행하는 CPU | 타이머를 등록한 CPU(4.1절) | 예약한 CPU | 큐에 넣은 CPU의 worker | 만든 종류에 따라 다르다(6.6절) |
| 예약 함수 | `add_timer()`, `mod_timer()` | `tasklet_schedule()` | `schedule_work()`, `schedule_delayed_work()` | `queue_work()`, `queue_delayed_work()` |
| 장점 | 실행 시각을 정할 수 있다. 주기 동작을 만들기 쉽다 | 예약 후 실행까지의 지연이 짧다. 같은 핸들러가 동시에 실행되지 않는다 | sleep할 수 있어 제약이 거의 없다. 큐를 만들 필요 없이 등록만 하면 된다 | sleep할 수 있다. 전용 큐라서 다른 드라이버의 작업에 밀리지 않는다 |
| 단점 | sleep 불가. 시각의 정밀도가 jiffies 단위이다 | sleep 불가. 오래 걸리면 시스템 반응이 느려진다. 새 코드에서는 권장하지 않는다(5.4절) | 실행 시점이 늦다. 커널 전체가 함께 쓰는 큐라서 뒤로 밀릴 수 있다 | 큐를 만들고 없애는 코드가 필요하다. 큐마다 자원을 쓴다 |
| 언제 쓰는가 | 일정 시간 뒤나 일정 주기로 짧은 일을 할 때 | 인터럽트 직후에 짧고 급한 뒷처리를 할 때 | sleep이 필요하거나 오래 걸리는 일반적인 뒷처리 | 작업이 많거나 오래 걸려 공용 큐를 막으면 안 될 때. 작업 순서를 보장해야 할 때 |
| 예 | 주기적인 장치 상태 확인, 응답 제한 시간 감시, LED 깜박임 | 수신한 데이터를 상위 계층으로 넘기기 | I2C 통신이 필요한 센서 값 읽기, 장치 재초기화 | 저장 장치나 파일 시스템의 입출력 뒷처리 |

# 4장 커널 타이머

## 4.1 커널 타이머의 개념

**커널 타이머**를 이용하면 일정 시간 후에 정해진 작업을 할 수 있다. 조금 더 활용하면 일정 시간 간격으로 정해진 작업을 할 수 있다. 예를 들어 일정 시간 간격으로 디바이스의 상태를 확인할 수 있다. 정해진 작업을 위해 호출되는 함수를 **타이머 핸들러**라고 한다.

타이머 핸들러의 성질은 다음과 같다.

| 성질 | 설명 |
|---|---|
| 문맥 | 인터럽트 핸들러처럼 비동기적으로 실행되는 인터럽트 문맥이다 |
| 제약 | 인터럽트 핸들러와 비슷한 제약이 있다. sleep과 스케줄링을 할 수 없다 |
| 하드웨어 인터럽트 | 인터럽트 핸들러와 달리 활성화되어 있는 상태이다. 타이머 핸들러가 실행되는 도중에 인터럽트 핸들러가 끼어들 수 있다 |
| 실행하는 CPU | 커널 타이머를 등록한 CPU가 타이머 핸들러도 실행한다 |

비동기적이라는 말은 드라이버의 다른 코드가 실행되는 흐름과 무관한 시점에 실행된다는 뜻이다.

> **[질문 답변]** 질문: 등록한 CPU에서만 실행되면 캐시 성능이 좋다는 것은 무슨 말인가?
>
> CPU 코어마다 캐시가 따로 있다. 캐시는 최근에 쓴 데이터를 코어 가까이에 보관해 두는 작고 빠른 메모리이다. 타이머를 등록한 CPU는 방금 타이머 구조체와 드라이버의 데이터를 다뤘다. 그 데이터가 그 CPU의 캐시에 남아 있을 가능성이 높다.
>
> 같은 CPU에서 핸들러를 실행하면 필요한 데이터를 캐시에서 바로 읽는다. 이것을 캐시 적중이라 한다. 다른 CPU에서 실행하면 그 CPU의 캐시에는 데이터가 없다. 메모리나 다른 코어의 캐시에서 다시 가져와야 하므로 느리다. 이것을 캐시 미스라 한다. "캐시 성능이 좋다"는 말은 캐시 적중이 많아 실행이 빠르다는 뜻이다.

![그림 4-1. 같은 CPU에서 핸들러를 실행할 때와 다른 CPU에서 실행할 때의 차이.](figures/fig-4-2.svg)

> **[주의]** "등록한 CPU가 실행한다"는 규칙에는 예외가 있다. 커널은 전력을 아끼기 위해 타이머를 다른 CPU로 옮길 수 있다. 반드시 특정 CPU에서 실행되어야 하면 타이머를 준비할 때 `flags`에 `TIMER_PINNED`를 지정한다. 일반적인 드라이버는 이 규칙에 의존하지 않도록 작성한다.

## 4.2 커널 타이머 API

> **[코드]** 목적: 커널 타이머를 나타내는 구조체와 타이머를 다루는 함수를 보인다.
>
> ```c
> struct timer_list;
>
> void timer_setup(struct timer_list *timer,
>                  void (*function)(struct timer_list *), u32 flags);
> DEFINE_TIMER(_name, _function);
> void add_timer(struct timer_list *timer);
> int del_timer(struct timer_list *timer);
> int mod_timer(struct timer_list *timer, unsigned long expires);
> ```

`struct timer_list`는 커널 타이머의 기본 구조체이다. 주요 멤버는 다음과 같다.

| 멤버 | 의미 |
|---|---|
| `unsigned long expires` | 타이머 핸들러가 호출될 시각. jiffies 단위이다 |
| `void (*function)(struct timer_list *)` | 타이머 핸들러를 가리킨다 |
| `u32 flags` | 옵션 |

| 함수·매크로 | 동작 | 리턴값 |
|---|---|---|
| `timer_setup()` | `timer`의 멤버인 `function`과 `flags`를 설정하고, 커널 타이머를 사용하기 위한 준비를 한다 | 없음 |
| `DEFINE_TIMER()` | `struct timer_list` 타입 변수 `_name`을 생성하고 `timer_setup()`의 역할을 수행한다 | - |
| `add_timer()` | 커널 타이머를 등록하여 활성화한다. jiffies가 `expires`에 도달하면 타이머 핸들러가 호출된다 | 없음 |
| `del_timer()` | 커널 타이머를 비활성화한다 | 활성 상태였으면 1, 비활성 상태였으면 0 |
| `mod_timer()` | `timer`의 `expires`를 갱신한다. jiffies가 `expires`에 도달하면 타이머 핸들러가 호출된다. 비활성 상태였으면 활성화한다 | 활성 상태였으면 1, 비활성 상태였으면 0 |

타이머는 한 번 실행되면 비활성 상태가 된다. 다시 실행하려면 `mod_timer()`나 `add_timer()`로 다시 등록해야 한다.

> **[주의]** `del_timer()`라는 이름은 커널 버전에 따라 쓸 수 없다. 커널 6.2에서 `timer_delete()`라는 새 이름이 생겼다. 예전 이름은 커널 6.15에서 제거된 것으로 알려져 있다(부록 E의 자료 4). 6.15 이후 커널에서는 `timer_delete()`를 쓴다.
>
> | 예전 이름 | 새 이름(6.2 이후) | 차이 |
> |---|---|---|
> | `del_timer()` | `timer_delete()` | 타이머를 비활성화하고 바로 리턴한다. 핸들러가 다른 CPU에서 실행 중일 수 있다 |
> | `del_timer_sync()` | `timer_delete_sync()` | 실행 중인 핸들러가 끝날 때까지 기다린 뒤 리턴한다 |

> **[보충]** 이미 활성 상태인 타이머에 `add_timer()`를 다시 호출하면 안 된다. 상태를 모를 때는 `mod_timer()`를 쓴다. `mod_timer()`는 활성 여부와 무관하게 안전하다.

## 4.3 실습 [EX12-02]: 커널 타이머로 LED ON/OFF

과제: 커널 타이머로 LED를 0.5초마다 켜고 끄는 코드를 분석한다.

![그림 4-2. 실습 코드의 시간 흐름. 타이머 핸들러가 스스로 다음 호출을 예약해 주기 동작을 만든다.](figures/fig-4-1.svg)

### 단계 1. 커널 타이머 구조체 생성

> **[코드]** 목적: 타이머 구조체 변수를 만든다.
>
> ```c
> static struct timer_list led_timer;
> ```

### 단계 2. 커널 타이머 준비 및 활성화

> **[코드]** 목적: 타이머 핸들러를 연결하고, 0.5초 뒤에 처음 호출되도록 등록한다. 드라이버의 초기화 코드에 넣는다.
>
> ```c
> timer_setup(&led_timer, led_timer_handler, 0);
> led_timer.expires = jiffies + (HZ/2);
> add_timer(&led_timer);
> ```

| 줄 | 동작 |
|---|---|
| `timer_setup(...)` | 커널 타이머를 준비한다. 핸들러는 `led_timer_handler`, 옵션은 없음(0)이다 |
| `led_timer.expires = ...` | 0.5초 후에 타이머 핸들러가 호출되도록 설정한다. `HZ/2`가 0.5초이다(1.2절) |
| `add_timer(...)` | 커널 타이머를 등록하고 활성화한다 |

### 단계 3. 커널 타이머 비활성화

> **[코드]** 목적: 타이머를 끈다. 드라이버의 종료 코드에 넣는다.
>
> ```c
> del_timer(&led_timer);
> ```

> **[주의]** 이 실습의 핸들러는 끝날 때마다 자기 자신을 다시 예약한다. `del_timer()`는 실행 중인 핸들러를 기다리지 않는다. 그래서 타이머를 끈 직후에 실행 중이던 핸들러가 타이머를 다시 켤 수 있다. 모듈이 내려간 뒤에 핸들러가 호출되면 커널이 멈춘다.
>
> 종료 코드에서는 핸들러가 끝나기를 기다리는 `timer_delete_sync()`(6.2 이전 이름은 `del_timer_sync()`)를 쓴다. 커널 6.2 이후에는 다시 예약되는 것까지 막아 주는 `timer_shutdown_sync()`가 더 안전하다.

### 단계 4. 타이머 핸들러 구현

> **[코드]** 목적: 호출될 때마다 LED 상태를 뒤집고, 0.5초 뒤에 다시 호출되도록 예약한다.
>
> 구성 요소: `toggle`은 LED 상태를 기억하는 정적 변수, `timer`는 커널이 넘겨주는 타이머 구조체의 주소이다.
>
> ```c
> static void led_timer_handler(struct timer_list *timer)
> {
>         static int toggle = 0;
>
>         printk("devtest: process %d(%s) is running %s()\n",
>                current->pid, current->comm, __FUNCTION__);
>
>         toggle ^= 1;
>         if (toggle) led_on();
>         else led_off();
>
>         mod_timer(timer, jiffies + HZ/2);
> }
> ```

| 부분 | 동작 |
|---|---|
| `printk(...)` | 현재 실행 중이던 태스크의 번호(`pid`)와 이름(`comm`), 함수 이름을 출력한다 |
| `toggle ^= 1;` | `toggle`의 값을 0이면 1로, 1이면 0으로 뒤집는다. `^`는 배타적 논리합(XOR) 연산이다 |
| `if (toggle) ...` | 타이머 핸들러가 호출될 때마다 LED가 켜짐과 꺼짐을 번갈아 한다 |
| `mod_timer(...)` | 0.5초 후에 타이머 핸들러가 다시 호출되도록 설정한다 |

> **[주의]** `current`를 "현재 실행 중인 태스크의 정보를 가진 전역 변수"로 이해하면 정확하지 않다. `current`는 매크로이다. 이 코드를 실행하는 CPU에서 지금 실행 중인 태스크의 `struct task_struct` 주소를 돌려준다. CPU마다 실행 중인 태스크가 다르므로 CPU마다 값이 다르다. 전역 변수 하나로는 이것을 나타낼 수 없다.
>
> `toggle ^= 1`이 `if ~ else`로 값을 바꾸는 것보다 빠르다고 단정할 수는 없다. 컴파일러가 최적화하면 두 방식의 차이는 거의 없다. 이 표현의 실제 장점은 한 줄로 간결하게 쓸 수 있다는 점이다.

### 단계 5. 동작 확인

모듈을 올린 뒤 LED가 0.5초마다 켜지고 꺼지는지 확인한다. 커널 메시지에는 다음과 같은 기록이 나온다.

> **[명령]** 목적: 타이머 핸들러가 출력한 커널 메시지를 확인한다. 아래는 실행 결과의 예이다. 줄 앞의 시각 정보는 생략했다.
>
> ```
> $ dmesg | tail
> devtest: process 0(swapper/0) is running led_timer_handler()
> devtest: process 5963(cpptools) is running led_timer_handler()
> devtest: process 0(swapper/0) is running led_timer_handler()
> devtest: process 0(swapper/0) is running led_timer_handler()
> devtest: process 0(swapper/0) is running led_timer_handler()
> devtest: process 0(swapper/0) is running led_timer_handler()
> ```

> **[질문 답변]** 질문: 타이머 핸들러를 실행하는 프로세스는 무엇인가? 타이머 핸들러의 동작은 누가 시켜 주는가?
>
> 타이머 핸들러를 실행하는 프로세스는 없다. 타이머 핸들러는 인터럽트 문맥에서 커널이 호출한다. 드라이버는 핸들러를 등록만 한다. jiffies가 `expires`에 도달하면 커널의 타이머 처리 코드가 핸들러를 호출한다.
>
> 그런데도 기록에 프로세스 이름이 찍히는 이유는 `current` 때문이다. 인터럽트 문맥에는 주인인 태스크가 없다. 이때 `current`는 타이머 핸들러가 끼어든 순간에 그 CPU에서 우연히 실행 중이던 태스크를 가리킨다. 그 태스크는 타이머 핸들러와 아무 관계가 없다.
>
> | 기록 | 의미 |
> |---|---|
> | `process 0(swapper/0)` | CPU0이 할 일이 없어 쉬고 있었다. `swapper/0`은 CPU0의 idle 태스크이다. 실행할 태스크가 없을 때 대신 실행된다 |
> | `process 5963(cpptools)` | 그 순간 `cpptools`라는 응용 프로그램이 실행 중이었다 |

> **[핵심]** `current`는 프로세스 문맥에서만 유효하다. 인터럽트 문맥에서는 무의미한 값이 나올 수 있다. 타이머 핸들러와 tasklet 핸들러에서 `current`의 값을 근거로 동작을 정하면 안 된다.

> **[보충]** 과제 설명에는 LED1과 LED2가 0.5초마다 켜지고 꺼진다고 되어 있다. 이 문서의 코드는 `led_on()`과 `led_off()`만 호출하므로 이 함수가 제어하는 LED가 깜박인다. LED가 두 개인 회로에서는 두 함수가 두 LED를 함께 제어하도록 구현되어 있어야 한다.

# 5장 tasklet

## 5.1 tasklet의 개념

**tasklet**은 인터럽트 핸들러가 남겨 놓은 작업을 나중에 처리한다. 인터럽트 핸들러는 가능한 빨리 일을 처리해야 한다. 그래서 급하지 않은 일이나 연산이 오래 걸리는 일은 나중에 처리할 필요가 있다. 이렇게 나중에 처리할 작업을 tasklet이 담당한다. 작업을 처리하기 위해 tasklet이 호출하는 함수를 **tasklet 핸들러**라고 한다.

tasklet 핸들러의 성질은 다음과 같다.

| 성질 | 설명 |
|---|---|
| 문맥 | 커널 타이머와 같이 인터럽트 문맥이다 |
| 제약 | 타이머 핸들러와 마찬가지로 인터럽트 핸들러와 비슷한 제약이 있다. sleep과 스케줄링을 할 수 없다 |
| 하드웨어 인터럽트 | 커널 타이머와 같이 활성화되어 있는 상태이다 |
| 실행 시점 | 타이머 핸들러와 달리 정해진 시간 후가 아니라 가급적 빨리 실행된다 |
| 실행하는 CPU | 항상 그것을 스케줄한 CPU가 실행한다 |
| 동시 실행 | 동일한 tasklet 핸들러는 동시에 실행되지 않는다. 다른 tasklet 핸들러와는 동시에 동작할 수 있다 |
| 켜고 끄기 | 비활성화되었다가 나중에 재활성화될 수 있다 |

> **[핵심]** 동일한 tasklet 핸들러는 여러 CPU에서 동시에 실행되지 않는다. 따라서 그 핸들러 혼자 쓰는 자원은 보호할 필요가 없다. 인터럽트 핸들러나 다른 tasklet 핸들러와 함께 쓰는 자원은 보호해야 한다.

> **[질문 답변]** 질문: tasklet을 등록해 주는 tasklet 스케줄이 따로 있는가? "스케줄되어 있다"는 "등록되어 있다"는 뜻인가?
>
> 그렇다. 여기서 "스케줄"은 "실행을 예약한다"는 뜻이다. `tasklet_schedule()`은 tasklet을 "실행 대기 목록"에 넣고, 커널에 tasklet을 처리할 일이 생겼다고 표시한다. 커널은 인터럽트 핸들러가 끝난 뒤 이 목록의 tasklet 핸들러를 차례로 호출한다. "스케줄되어 있다"는 이 목록에 들어 있고 아직 실행되지 않았다는 뜻이다.
>
> 이 "스케줄"은 태스크의 실행 순서를 정하는 스케줄러와 관계가 없다. tasklet은 태스크가 아니다. 스케줄러는 tasklet을 다루지 않는다. 이름이 비슷할 뿐이다.

타이머 핸들러와 tasklet 핸들러를 비교하면 다음과 같다.

| 구분 | 타이머 핸들러 | tasklet 핸들러 |
|---|---|---|
| 문맥 | 인터럽트 문맥 | 인터럽트 문맥 |
| sleep, 스케줄링 | 불가 | 불가 |
| 하드웨어 인터럽트 | 활성 | 활성 |
| 실행 시점 | 지정한 시각 이후 | 가급적 빨리 |
| 실행하는 CPU | 등록한 CPU(4.1절) | 스케줄한 CPU |

## 5.2 tasklet API

### 구조체와 초기화

> **[코드]** 목적: tasklet을 나타내는 구조체와 초기화 방법을 보인다.
>
> ```c
> struct tasklet_struct
> {
>         atomic_t count;
>         void (*callback)(struct tasklet_struct *t);
>         ...
> }; /* linux/interrupt.h */
>
> void tasklet_setup(struct tasklet_struct *t,
>                    void (*callback)(struct tasklet_struct *));
> DECLARE_TASKLET(name, _callback);
> DECLARE_TASKLET_DISABLED(name, _callback);
> ```

| 멤버 | 의미 |
|---|---|
| `count` | 카운터이다. 값이 0인 경우에만 tasklet이 활성화된다 |
| `callback` | tasklet 핸들러의 주소 |

| 함수·매크로 | 동작 |
|---|---|
| `tasklet_setup()` | `t`가 가리키는 `struct tasklet_struct` 구조체를 활성 상태로 초기화한다. `t->callback`에 `callback`을 대입한다 |
| `DECLARE_TASKLET()` | `struct tasklet_struct` 타입 변수 `name`을 활성 상태로 생성하고 초기화한다. `name.callback`에 `_callback`을 대입한다 |
| `DECLARE_TASKLET_DISABLED()` | 위와 같되 비활성 상태로 생성한다 |

> **[주의]** 이 형태는 커널 5.9 이후의 것이다. 그 이전 커널에서는 `DECLARE_TASKLET(name, func, data)`처럼 인자가 3개였고, 핸들러의 인자도 `unsigned long`이었다. 예전 커널용 예제를 참고할 때는 형태가 다르다는 점에 주의한다.

### 스케줄과 제어

> **[코드]** 목적: tasklet의 실행을 예약하고, 켜고 끄고, 중지한다.
>
> ```c
> void tasklet_schedule(struct tasklet_struct *t);
> void tasklet_enable(struct tasklet_struct *t);
> void tasklet_disable(struct tasklet_struct *t);
> void tasklet_kill(struct tasklet_struct *t);
> ```

| 함수 | 동작 |
|---|---|
| `tasklet_schedule()` | tasklet을 스케줄한다. 이후 tasklet 핸들러가 호출된다 |
| `tasklet_enable()` | tasklet을 활성화한다 |
| `tasklet_disable()` | tasklet을 비활성화한다 |
| `tasklet_kill()` | tasklet을 중지한다. tasklet이 이미 스케줄되어 있는 경우 tasklet 핸들러가 종료될 때까지 기다린 후 중지한다 |

`tasklet_schedule()`을 호출했을 때의 동작은 그 tasklet의 현재 상태에 따라 다르다.

| 호출 시점의 상태 | 결과 |
|---|---|
| 스케줄되어 있지 않다 | 스케줄된다. 이후 핸들러가 한 번 호출된다 |
| 이미 스케줄되었고 핸들러가 실행 전이다 | 이 요청은 무시된다. 핸들러는 한 번만 호출된다 |
| 이미 스케줄되었고 핸들러가 실행 중이다 | 현재 실행이 끝난 뒤 핸들러가 한 번 더 실행된다 |

> **[핵심]** 어떤 경우든 동일한 tasklet 핸들러는 동시에 실행되지 않음이 보장된다.

> **[보충]** 이 규칙 때문에 인터럽트가 짧은 간격으로 여러 번 발생해도 tasklet 핸들러는 그보다 적게 호출될 수 있다. 핸들러는 "한 번 호출에 쌓인 일을 모두 처리한다"는 방식으로 작성한다.
>
> `tasklet_disable()`은 횟수를 센다. 두 번 비활성화하면 `tasklet_enable()`도 두 번 호출해야 활성 상태가 된다. 비활성 상태에서 스케줄된 tasklet은 활성화된 뒤에 실행된다.
>
> `tasklet_kill()`은 기다릴 수 있는 함수이므로 인터럽트 문맥에서 호출하면 안 된다.

## 5.3 실습 [EX12-03]: tasklet으로 LED ON/OFF

과제: Key를 누르면 tasklet으로 LED를 0.3초 동안 켰다가 끄는 코드를 분석한다.

![그림 5-1. 실습 코드의 실행 흐름. 인터럽트 핸들러는 예약만 하고 끝나며, LED 제어는 tasklet 핸들러가 한다.](figures/fig-5-1.svg)

### 단계 1. tasklet 구조체 생성 및 초기화

> **[코드]** 목적: tasklet 핸들러를 선언하고, 그 핸들러를 가진 tasklet `my_tasklet`을 만든다.
>
> ```c
> void my_tasklet_function(struct tasklet_struct *t);
> DECLARE_TASKLET(my_tasklet, my_tasklet_function);
> ```

### 단계 2. tasklet 스케줄

> **[코드]** 목적: Key 인터럽트 핸들러에서 tasklet의 실행을 예약한다.
>
> 핵심 동작: `tasklet_schedule()`은 예약만 하고 바로 리턴한다. 이후 가급적 빨리 tasklet 핸들러가 실행된다.
>
> ```c
> irqreturn_t key_isr(int irq, void *dev_id)
> {
>         static int count;
>
>         printk("devtest: %s(): count = %d\n", __FUNCTION__, ++count);
>
>         tasklet_schedule(&my_tasklet);
>
>         return IRQ_HANDLED;
> }
> ```

### 단계 3. tasklet 핸들러 구현

> **[코드]** 목적: LED를 켜고 0.3초 뒤에 끈다.
>
> 핵심 동작: tasklet 핸들러는 인터럽트 문맥이므로 sleep할 수 없다. 그래서 지연에 `msleep()`이 아니라 busy waiting 방식의 `mdelay()`를 쓴다(2.5절).
>
> ```c
> void my_tasklet_function(struct tasklet_struct *t)
> {
>         printk("devtest: process %d(%s) is running %s()\n",
>                current->pid, current->comm, __FUNCTION__);
>
>         led_on();
>
>         mdelay(300);
>
>         led_off();
> }
> ```

> **[주의]** `mdelay(300)`은 동작을 눈으로 확인하기 위한 것이다. 이 0.3초 동안 해당 CPU는 다른 tasklet과 태스크를 실행하지 못한다. 실제 드라이버에서는 tasklet 핸들러 안에서 이렇게 길게 지연하지 않는다. 0.3초를 기다려야 하는 일은 sleep할 수 있는 work 핸들러로 옮긴다(6.3절, 6.5절).

### 단계 4. tasklet 중지

> **[코드]** 목적: 드라이버를 내릴 때 tasklet을 중지한다. `device_exit()` 함수에 넣는다.
>
> ```c
> tasklet_kill(&my_tasklet);
> ```

> **[보충]** 종료 코드에서는 인터럽트를 먼저 해제(`free_irq()`)한 뒤에 `tasklet_kill()`을 호출한다. 순서가 반대이면 tasklet을 중지한 직후에 인터럽트가 발생해 tasklet이 다시 스케줄될 수 있다.

### 단계 5. 동작 확인

모듈을 올린 뒤 Key를 누르면 LED가 0.3초 동안 켜졌다가 꺼지는지 확인한다.

> **[질문 답변]** 질문: tasklet 핸들러를 실행하는 프로세스는 무엇인가?
>
> 타이머 핸들러와 같다(4.3절). tasklet 핸들러는 인터럽트 문맥에서 커널이 호출하므로 실행하는 프로세스가 없다. `printk()`가 출력하는 `current->pid`와 `current->comm`은 그 순간 우연히 실행 중이던 태스크의 것이다. Key를 누를 때마다 다른 이름이 나올 수 있다.
>
> 시스템이 바쁠 때는 `ksoftirqd/0` 같은 이름이 나올 수 있다. 처리할 softirq가 많이 쌓이면 커널이 이 이름의 커널 스레드에게 처리를 맡기기 때문이다. 이때에도 tasklet 핸들러 안에서는 sleep할 수 없다.

## 5.4 tasklet의 현재 위상

> **[주의]** tasklet은 현재 커널에서 사용을 권장하지 않는(deprecated) 구조이다. 커널 개발자들은 tasklet을 없애는 방향으로 작업하고 있다. 커널 6.9에는 tasklet을 대체하기 위한 BH workqueue가 추가되었다. 기존 드라이버의 tasklet을 BH workqueue로 바꾸는 작업이 진행되고 있다(부록 E의 자료 5). 기준 시점은 2026년 12월이다.
>
> tasklet은 기존 드라이버에 많이 남아 있으므로 읽고 이해할 수 있어야 한다. 새 드라이버를 작성할 때는 다음 방법을 먼저 검토한다.
>
> | 필요한 것 | 권장하는 방법 |
> |---|---|
> | sleep할 수 있는 뒷처리 | workqueue(6장) 또는 `request_threaded_irq()` |
> | 인터럽트 직후의 짧고 급한 뒷처리 | BH workqueue(`system_bh_wq`에 `queue_work()`) |

# 6장 workqueue

## 6.1 workqueue의 개념

**workqueue**는 work item들을 저장하는 큐이다. 각 **work item**은 실행될 함수를 포함하고 있다. 이 함수를 **work 핸들러**라고 한다. work 핸들러는 **worker**에 의해 설정된 정책에 따라 실행된다.

![그림 6-1. workqueue의 구조. workqueue에 work item이 쌓이고, worker가 그것을 꺼내 실행한다.](figures/fig-6-1.svg)

worker는 커널 스레드로 동작하는 프로세스 문맥이다. worker는 필요에 따라 생성되며 이름은 다음과 같은 형식을 갖는다.

| 이름의 예 | 의미 |
|---|---|
| `kworker/0:1` | 0번 CPU의 1번 worker |
| `kworker/u:2` | 특정 CPU에 소속되지 않은(UNBOUND) 2번 worker |

> **[핵심]** tasklet 핸들러는 인터럽트 문맥이고, work 핸들러는 프로세스 문맥이다. 따라서 work 핸들러는 작성할 때 제약 사항이 거의 없다. sleep과 스케줄링을 할 수 있다.

| 구분 | tasklet 핸들러 | work 핸들러 |
|---|---|---|
| 문맥 | 인터럽트 문맥 | 프로세스 문맥 |
| 실행 주체 | 커널이 직접 호출한다. 주인인 태스크가 없다 | worker(커널 스레드)가 호출한다 |
| sleep, 스케줄링 | 불가 | 가능 |
| 지연 방법 | `mdelay()` 등 delay 계열 | `msleep()` 등 sleep 계열 |
| 실행 시점 | 가급적 빨리 | 스케줄러가 worker를 실행할 때 |

> **[보충]** 실제 시스템에서 UNBOUND worker의 이름에는 `u` 뒤에 숫자가 붙는다. 예를 들어 `kworker/u8:2`이다. 이름 끝에 `H`가 붙은 worker는 우선순위가 높은 worker이다. 현재 있는 worker는 다음 명령으로 확인한다.
>
> ```
> $ ps -ef | grep kworker
> ```

workqueue는 두 종류로 쓴다.

| 종류 | 설명 | 해당 절 |
|---|---|---|
| global workqueue | 커널이 미리 만들어 둔 공용 workqueue. 모든 드라이버가 함께 쓴다 | 6.2~6.5절 |
| local workqueue | 드라이버가 직접 만들어 혼자 쓰는 workqueue | 6.6~6.7절 |

## 6.2 work item API

> **[코드]** 목적: work item을 나타내는 구조체와, work item을 만들고 global workqueue에 넣는 방법을 보인다.
>
> ```c
> typedef void (*work_func_t)(struct work_struct *work);
> struct work_struct {
>         work_func_t func;
>         ...
> }; /* linux/workqueue.h */
>
> DECLARE_WORK(work_struct n, work_func_t f);
> INIT_WORK(work_struct *_work, work_func_t _func);
> int schedule_work(struct work_struct *work);
> ```

`struct work_struct`는 work item을 표현하는 구조체이다. 멤버 `func`는 work 핸들러의 주소이다.

| 함수·매크로 | 역할 | 동작 |
|---|---|---|
| `DECLARE_WORK()` | work item 선언과 초기화 | `n`을 선언하고 `n.func`에 `f`를 대입한다 |
| `INIT_WORK()` | work item 초기화 | work item 변수가 이미 존재하는 경우에 쓴다. `_work`의 멤버들을 초기화하고 `_work->func`에 `_func`를 대입한다 |
| `schedule_work()` | work item 스케줄링 | work item을 global workqueue에 삽입한다 |

`schedule_work()`의 동작은 그 work item의 현재 상태에 따라 다르다.

| 호출 시점의 상태 | 결과 | 리턴값 |
|---|---|---|
| global workqueue에 없다 | 큐에 삽입된다 | 0이 아닌 값(성공) |
| 동일한 work item이 이미 global workqueue에 있다 | 삽입되지 않는다 | 0(실패) |
| 동일한 work item의 핸들러가 수행 중이다 | 큐에 삽입된다. 기존 핸들러가 종료된 후에 다시 수행된다 | 0이 아닌 값(성공) |

> **[핵심]** 어떤 경우든 동일한 work item의 핸들러는 동시에 실행되지 않음이 보장된다. 이 규칙은 tasklet의 규칙(5.2절)과 같다.

> **[질문 답변]** 질문: global workqueue의 장점과 단점은 무엇인가? 장점은 실행하고 싶은 것을 등록하면 된다는 것이고, 단점은 실행 시점이 뒤로 밀릴 수 있다는 것인가?
>
> 그렇다. 정리하면 다음과 같다.
>
> | 구분 | 내용 |
> |---|---|
> | 장점 | workqueue를 만들거나 없앨 필요가 없다. work item을 만들어 `schedule_work()`로 등록하기만 하면 된다. worker를 커널 전체가 함께 쓰므로 자원이 절약된다 |
> | 단점 | 커널의 다른 코드와 드라이버도 같은 큐를 쓴다. 다른 work item이 많거나 오래 걸리면 실행 시점이 뒤로 밀릴 수 있다 |
> | 주의할 점 | 반대로 내 work 핸들러가 오래 걸리면 다른 드라이버의 작업을 늦춘다. 오래 걸리는 작업이 많다면 local workqueue를 쓴다(6.6절) |

> **[보충]** 최근 커널에서 `schedule_work()`의 리턴형은 `int`가 아니라 `bool`이다. 0과 0이 아닌 값이라는 의미는 같다.
>
> global workqueue의 커널 내부 이름은 `system_wq`이다. 커널 6.18부터 이 이름을 `system_percpu_wq`로 바꾸는 작업이 진행되고 있다(부록 E의 자료 6). `schedule_work()`를 쓰는 드라이버 코드는 이 변경의 영향을 받지 않는다.

## 6.3 실습 [EX12-04]: global workqueue로 LED ON/OFF

과제: Key를 누르면 workqueue로 LED를 0.3초 동안 켰다가 끄는 코드를 분석한다.

### 단계 1. work item 구조체 생성 및 초기화

> **[코드]** 목적: work 핸들러를 선언하고, 그 핸들러를 가진 work item `my_work`를 만든다.
>
> ```c
> void my_work_function(struct work_struct *work);
> DECLARE_WORK(my_work, my_work_function);
> ```

### 단계 2. work item 스케줄

> **[코드]** 목적: Key 인터럽트 핸들러에서 work item을 global workqueue에 넣는다.
>
> 핵심 동작: `schedule_work()`가 0을 리턴하면 같은 work item이 이미 큐에 있다는 뜻이다. 이때 메시지를 출력한다.
>
> ```c
> irqreturn_t key_isr(int irq, void *dev_id)
> {
>         static int count;
>         printk("devtest: %s(): count = %d\n", __FUNCTION__, ++count);
>         if (schedule_work(&my_work) == 0) {
>                 printk("devtest: already exists!\n");
>         }
>         return IRQ_HANDLED;
> }
> ```

`schedule_work()`는 sleep하지 않는다. 그래서 인터럽트 핸들러에서 호출할 수 있다.

### 단계 3. work 핸들러 구현

> **[코드]** 목적: LED를 켜고 0.3초 뒤에 끈다.
>
> 핵심 동작: work 핸들러는 프로세스 문맥이므로 sleep할 수 있다. 그래서 지연에 `msleep()`을 쓴다. 기다리는 동안 CPU는 다른 태스크를 실행한다.
>
> ```c
> void my_work_function(struct work_struct *work)
> {
>         printk("devtest: process %d(%s) is running %s()\n",
>                current->pid, current->comm, __FUNCTION__);
>
>         led_on();
>
>         msleep(300);
>
>         led_off();
> }
> ```

5.3절의 tasklet 핸들러와 비교하면 지연 함수만 다르다. `mdelay(300)`이 `msleep(300)`으로 바뀌었다.

### 단계 4. 동작 확인

모듈을 올린 뒤 Key를 누르면 LED가 0.3초 동안 켜졌다가 꺼지는지 확인한다.

> **[질문 답변]** 질문: work 핸들러를 실행하는 프로세스는 무엇인가?
>
> worker이다. `printk()`의 출력에는 `kworker/0:1`과 같은 이름이 나온다. 타이머 핸들러와 tasklet 핸들러의 경우(4.3절, 5.3절)와 달리 이 값은 의미가 있다. work 핸들러는 프로세스 문맥에서 실행되고, 그 주인인 태스크가 바로 worker이기 때문이다. Key를 여러 번 눌러도 이름은 항상 `kworker/`로 시작한다.

> **[보충]** 드라이버의 종료 코드에서는 인터럽트를 해제한 뒤 `cancel_work_sync(&my_work);`를 호출한다. 이 함수는 큐에 남아 있는 work item을 취소하고, 실행 중인 핸들러가 있으면 끝날 때까지 기다린다. 호출하지 않으면 모듈이 내려간 뒤에 핸들러가 실행되어 커널이 멈출 수 있다.

## 6.4 지연 work item

**지연 work item**은 일정 시간 지연 후에 work 핸들러를 실행한다.

> **[코드]** 목적: 지연 work item을 나타내는 구조체와, 만들고 스케줄하는 방법을 보인다.
>
> ```c
> struct delayed_work {
>         struct work_struct work;
>         ...
> }; /* linux/workqueue.h */
>
> DECLARE_DELAYED_WORK(struct delayed_work n, work_func_t f);
> INIT_DELAYED_WORK(struct delayed_work *_work, work_func_t _func);
> int schedule_delayed_work(struct delayed_work *work, unsigned long delay);
> ```

`struct delayed_work`는 지연 work item을 표현하는 구조체이다. 멤버 `work`는 work item을 표현하는 구조체이다. 즉 지연 work item은 work item에 시간을 재는 타이머를 덧붙인 것이다.

| 함수·매크로 | 역할 | 동작 |
|---|---|---|
| `DECLARE_DELAYED_WORK()` | 지연 work item의 선언 및 초기화 | `n`을 선언하고 `n.work.func`에 `f`를 대입한다 |
| `INIT_DELAYED_WORK()` | 지연 work item 초기화 | 지연 work item 변수가 이미 존재하는 경우에 쓴다. `_work`의 멤버들을 초기화하고 `_work->work.func`에 `_func`를 대입한다 |
| `schedule_delayed_work()` | 지연 work item 스케줄 | 지연 work item을 global workqueue에 삽입한다. jiffies 단위의 `delay` 이후에 work 핸들러가 실행된다 |

`schedule_delayed_work()`의 규칙은 `schedule_work()`와 같다(6.2절). 동일한 지연 work item이 이미 예약되어 있으면 0(실패)을 리턴한다. 핸들러가 수행 중이면 예약되고, 기존 핸들러가 종료된 후에 다시 수행된다. 동일한 지연 work item의 핸들러는 동시에 실행되지 않음이 보장된다.

> **[보충]** `delay` 동안 work item은 workqueue에 들어 있지 않다. 커널 타이머가 시간을 잰다. 시간이 되면 타이머가 work item을 workqueue에 넣고, 그때 worker가 핸들러를 실행한다. 그래서 실제 실행은 `delay`보다 조금 더 늦을 수 있다.

## 6.5 실습 [EX12-05]: 지연 global workqueue로 LED ON/OFF

과제: Key를 누르면 지연 workqueue로 LED를 약 0.3초 동안 켰다가 끄는 코드를 분석한다.

### 단계 1. 지연 work item 구조체 생성 및 초기화

> **[코드]** 목적: work 핸들러를 선언하고, 그 핸들러를 가진 지연 work item `my_delayed_work`를 만든다.
>
> ```c
> void my_delayed_work_function(struct work_struct *work);
> DECLARE_DELAYED_WORK(my_delayed_work, my_delayed_work_function);
> ```

`DECLARE_DELAYED_WORK()`의 첫 인자는 만들 변수의 이름, 둘째 인자는 work 핸들러이다. 핸들러의 인자는 지연 work item에서도 `struct work_struct *`이다.

### 단계 2. 지연 work item 스케줄

> **[코드]** 목적: Key 인터럽트 핸들러에서 LED를 켜고, 약 0.3초 뒤에 work 핸들러가 실행되도록 예약한다.
>
> 핵심 동작: 스케줄하기 전에 LED를 켠다. `HZ/3`은 1/3초이다.
>
> ```c
> irqreturn_t key_isr(int irq, void *dev_id)
> {
>         static int count;
>         printk("devtest: %s(): count = %d\n", __FUNCTION__, ++count);
>         led_on();
>         if (schedule_delayed_work(&my_delayed_work, HZ/3) == 0) {
>                 printk("devtest: already exists!\n");
>         }
>         return IRQ_HANDLED;
> }
> ```

### 단계 3. work 핸들러 구현

> **[코드]** 목적: LED를 끈다.
>
> 핵심 동작: 지연은 커널이 이미 처리했다. 핸들러는 delay 후에 LED를 끄기만 하면 된다.
>
> ```c
> void my_delayed_work_function(struct work_struct *work)
> {
>         printk("devtest: process %d(%s) is running %s()\n",
>                current->pid, current->comm, __FUNCTION__);
>
>         led_off();
> }
> ```

### 단계 4. 동작 확인

모듈을 올린 뒤 Key를 누르면 LED가 약 0.3초 동안 켜졌다가 꺼지는지 확인한다. work 핸들러를 실행하는 프로세스는 6.3절과 같이 worker(`kworker/...`)이다.

![그림 6-2. 6.3절의 방식 (a)와 이 절의 방식 (b)의 비교.](figures/fig-6-2.svg)

> **[질문 답변]** 질문: 일정 시간이 지난 후 동작하므로 global workqueue에 work item을 넣는 방식보다 효율적인가? 실제로 SD 카드 부팅 때 사용하는가?
>
> "일정 시간 뒤에 한 번 실행한다"는 목적에는 지연 work item이 더 효율적이다. 6.3절의 방식은 work 핸들러가 `msleep(300)`으로 기다린다. 그 0.3초 동안 worker 하나가 이 일에 묶여 다른 work item을 처리하지 못한다. 지연 work item은 기다리는 동안 worker를 쓰지 않는다. 시간은 커널 타이머가 잰다. 핸들러는 시간이 된 뒤에 할 일만 하고 바로 끝난다.
>
> 두 방식은 용도가 다르다. 지금 바로 시작할 일은 work item으로, 일정 시간 뒤에 시작할 일은 지연 work item으로 처리한다.
>
> SD 카드 쪽 커널 코드도 지연 work item을 쓴다. SD/MMC 호스트 드라이버는 카드가 꽂히거나 빠진 것을 감지하면, 접점이 안정될 때까지 잠시 기다린 뒤 카드를 확인하는 작업을 지연 work item으로 예약한다. 부팅할 때 카드를 처음 찾는 과정도 같은 work 핸들러가 수행한다. 이 설명은 커널 소스와 직접 대조하지 못했다(부록 E).

> **[주의]** `HZ/3`은 정확히 0.3초가 아니다. 1/3초, 즉 약 0.33초이다. 또 정수 나눗셈이므로 HZ 값에 따라 오차가 생긴다. HZ가 250이면 `HZ/3`은 83이고 0.332초이다. 0.3초를 정확히 나타내려면 `msecs_to_jiffies(300)`을 쓴다(1.2절).
>
> 이 코드에서 LED가 켜진 동안 Key를 다시 누르면 `schedule_delayed_work()`가 0을 리턴한다. 꺼지는 시각은 처음 예약한 시각 그대로이다. 누를 때마다 꺼지는 시각을 뒤로 미루려면 `mod_delayed_work()`를 쓴다.

> **[보충]** 드라이버의 종료 코드에서는 인터럽트를 해제한 뒤 `cancel_delayed_work_sync(&my_delayed_work);`를 호출한다.

## 6.6 local workqueue

**local workqueue**는 드라이버가 직접 만들어 쓰는 workqueue이다.

> **[코드]** 목적: workqueue를 나타내는 구조체와, local workqueue를 만들고 없애고 work item을 넣는 함수를 보인다.
>
> ```c
> struct workqueue_struct {
>         char name[WQ_NAME_LEN];
>         ...
> }; /* kernel/workqueue.c */
>
> struct workqueue_struct *create_workqueue(char *name);
> struct workqueue_struct *create_singlethread_workqueue(char *name);
> static struct workqueue_struct *alloc_ordered_workqueue(const char *name,
>                                                         unsigned int);
> void destroy_workqueue(struct workqueue_struct *wq);
>
> int queue_work(struct workqueue_struct *wq, struct work_struct *work);
> int queue_delayed_work(struct workqueue_struct *wq,
>                        struct delayed_work *work, unsigned long delay);
> ```

`struct workqueue_struct`는 workqueue를 표현하는 구조체이다. 멤버 `name`은 workqueue의 이름이다.

| 함수 | 역할 | 동작 |
|---|---|---|
| `create_workqueue()` | local workqueue 생성 | work item이 특정 CPU에 소속된 worker에 의해 처리된다 |
| `create_singlethread_workqueue()`, `alloc_ordered_workqueue()` | local workqueue 생성 | work item이 특정 CPU에 소속되지 않은(UNBOUND) worker에 의해 처리된다 |
| `destroy_workqueue()` | local workqueue 제거 | `wq`를 제거한다 |
| `queue_work()` | work item을 스케줄 | `work`를 `wq`에 삽입한다. 동일한 work item이 `wq`에 있는 경우 0을 리턴한다 |
| `queue_delayed_work()` | 지연된 work item을 스케줄 | `work`를 `wq`에 삽입한다. jiffies 단위의 `delay` 이후 work 핸들러가 실행된다. 동일한 지연 work item이 `wq`에 있는 경우 0을 리턴한다 |

global workqueue와 마찬가지로 동일한 work item의 핸들러는 동시에 실행되지 않음이 보장된다. `schedule_work()`와 `queue_work()`의 차이는 work item을 넣는 큐뿐이다.

| 구분 | global workqueue | local workqueue |
|---|---|---|
| 만드는 주체 | 커널이 미리 만들어 둔다 | 드라이버가 만든다 |
| work item 넣기 | `schedule_work(&work)` | `queue_work(wq, &work)` |
| 지연 work item 넣기 | `schedule_delayed_work(&dwork, delay)` | `queue_delayed_work(wq, &dwork, delay)` |
| 없애기 | 필요 없다 | `destroy_workqueue(wq)` |
| 다른 드라이버의 영향 | 받는다 | 받지 않는다 |

> **[보충]** 두 생성 함수의 차이를 더 정확히 적으면 다음과 같다.
>
> | 함수 | 만들어지는 workqueue |
> |---|---|
> | `create_workqueue()` | CPU마다 worker 풀을 쓰는 bound workqueue. work item은 그것을 큐에 넣은 CPU의 worker가 실행한다 |
> | `create_singlethread_workqueue()` | unbound workqueue이면서, work item을 넣은 순서대로 한 번에 하나씩 실행한다. 내부적으로 `alloc_ordered_workqueue()`를 호출한다 |
>
> `alloc_ordered_workqueue()`의 실제 형태는 `alloc_ordered_workqueue(fmt, flags, ...)`인 매크로이다. 첫 인자는 이름을 만드는 형식 문자열이다.

> **[주의]** `create_workqueue()`와 `create_singlethread_workqueue()`는 예전 방식의 함수이다. 새 코드에서는 `alloc_workqueue()`나 `alloc_ordered_workqueue()`를 직접 쓰도록 권장한다. 커널 6.18부터는 `alloc_workqueue()`를 호출할 때 `WQ_PERCPU`(bound)와 `WQ_UNBOUND` 중 하나를 명시하도록 바뀌고 있다(부록 E의 자료 6).

> **[질문 답변]** 질문: local workqueue에는 두 가지 큐가 있다. bound는 캐시 성능이 좋지만 작업이 밀릴 수 있고, unbound는 캐시 성능이 떨어지지만 작업이 밀리지 않는가?
>
> 방향은 맞다. 다만 "unbound는 밀리지 않는다"는 보장은 없다. 덜 밀릴 뿐이다.
>
> | 구분 | bound | unbound |
> |---|---|---|
> | work 핸들러를 실행하는 CPU | work item을 큐에 넣은 CPU | 스케줄러가 고른 CPU |
> | 캐시 | 유리하다. 큐에 넣은 CPU의 캐시에 관련 데이터가 남아 있다(4.1절) | 불리할 수 있다. 다른 CPU에서 실행되면 캐시 미스가 난다 |
> | 그 CPU가 바쁠 때 | 다른 CPU가 쉬고 있어도 기다린다. 작업이 밀릴 수 있다 | 쉬는 CPU로 옮겨 실행할 수 있다. 덜 밀린다 |
> | 어울리는 작업 | 짧고 자주 발생하는 작업 | 오래 걸리는 작업, 실행 위치가 중요하지 않은 작업 |

![그림 6-3. bound workqueue와 unbound workqueue의 차이.](figures/fig-6-3.svg)

## 6.7 실습 [EX12-06]: local workqueue로 LED ON/OFF

과제: Key를 누르면 local workqueue로 LED를 0.3초 동안 켰다가 끄는 코드를 분석한다.

### 단계 1. local workqueue를 위한 포인터 생성

> **[코드]** 목적: 만들 workqueue의 주소를 담을 포인터를 선언한다.
>
> ```c
> static struct workqueue_struct *my_workqueue;
> ```

### 단계 2. work item 생성 및 초기화

> **[코드]** 목적: work 핸들러를 선언하고 work item을 만든다. 6.3절의 단계 1과 같다.
>
> ```c
> void my_work_function(struct work_struct *work);
> DECLARE_WORK(my_work, my_work_function);
> ```

### 단계 3. local workqueue 생성

> **[코드]** 목적: 이름이 `my_wqd`인 local workqueue를 만든다. 드라이버의 초기화 코드에 넣는다.
>
> 핵심 동작: 생성에 실패하면 NULL이 리턴된다. 이때 메모리 부족 오류(`-ENOMEM`)를 돌려주고 초기화를 중단한다.
>
> ```c
> my_workqueue = create_singlethread_workqueue("my_wqd");
> if (my_workqueue == NULL) return -ENOMEM;
> ```

### 단계 4. local workqueue 제거

> **[코드]** 목적: 드라이버를 내릴 때 workqueue를 없앤다. `device_exit()` 함수에 넣는다.
>
> ```c
> destroy_workqueue(my_workqueue);
> ```

> **[보충]** `destroy_workqueue()`는 큐에 남아 있는 work item이 모두 실행될 때까지 기다린 뒤 큐를 없앤다. 인터럽트를 먼저 해제한 다음에 호출한다. 순서가 반대이면 없어진 큐에 work item을 넣게 된다.

### 단계 5. workqueue 스케줄링

> **[코드]** 목적: Key 인터럽트 핸들러에서 work item을 local workqueue에 넣는다.
>
> 핵심 동작: 6.3절의 `schedule_work(&my_work)`가 `queue_work(my_workqueue, &my_work)`로 바뀌었다. 첫 인자가 넣을 큐이다.
>
> ```c
> irqreturn_t key_isr(int irq, void *dev_id)
> {
>         static int count;
>         printk("devtest: %s(): count = %d\n", __FUNCTION__, ++count);
>         if (queue_work(my_workqueue, &my_work) == 0) {
>                 printk("devtest: already exists!\n");
>         }
>         return IRQ_HANDLED;
> }
> ```

### 단계 6. workqueue 핸들러 구현

> **[코드]** 목적: LED를 켜고 0.3초 뒤에 끈다. 6.3절의 work 핸들러와 같다.
>
> ```c
> void my_work_function(struct work_struct *work)
> {
>         printk("devtest: process %d(%s) is running %s()\n",
>                current->pid, current->comm, __FUNCTION__);
>
>         led_on();
>         msleep(300);
>         led_off();
> }
> ```

### 단계 7. 동작 확인

모듈을 올린 뒤 Key를 누르면 LED가 0.3초 동안 켜졌다가 꺼지는지 확인한다.

> **[질문 답변]** 질문: work 핸들러를 실행하는 프로세스는 무엇인가?
>
> 이 실습에서도 worker이다. `create_singlethread_workqueue()`로 만든 workqueue는 unbound이므로(6.6절), 출력되는 이름은 `kworker/u8:2`처럼 `u`가 들어간 형태일 것으로 예상된다. 번호는 시스템마다 다르다. 이 결과는 실제 보드에서 확인하지 못했다(부록 E).

> **[보충]** 모듈을 올린 상태에서 `ps -ef | grep my_wqd`를 실행하면 `my_wqd`라는 이름의 커널 스레드가 보일 수 있다. 이 스레드는 평소에 work 핸들러를 실행하는 worker가 아니다. 메모리가 부족해 새 worker를 만들 수 없는 비상 상황에서 대신 work item을 처리하는 예비 스레드이다.

# 부록 A. 핵심 명령어와 공식

## A.1 명령어

| 명령 | 용도 | 본문 |
|---|---|---|
| `dmesg \| tail` | 드라이버의 `printk()` 메시지 확인 | 4.3절 |
| `ps -ef \| grep kworker` | 현재 있는 worker 확인 | 6.1절 |
| `top` | 지연 방법별 CPU 사용률 비교 | 2.7절 |
| `zcat /proc/config.gz \| grep "CONFIG_HZ="` | 커널의 HZ 확인. 먼저 `sudo modprobe configs` 실행 | 1.5절 |

## A.2 시간 공식

| 구하는 값 | 공식 | 본문 |
|---|---|---|
| 틱 하나의 길이 | 1 ÷ HZ초 | 1.1절 |
| n초 후의 jiffies | j + n × HZ | 1.2절 |
| 흐른 시간 | (j2 − j1) ÷ HZ초 | 1.2절 |
| 1초, 0.5초, 1/3초의 jiffies 값 | `HZ`, `HZ/2`, `HZ/3` | 1.2절, 6.5절 |
| 밀리초를 jiffies로 | `msecs_to_jiffies(ms)` | 1.2절 |
| jiffies가 한 바퀴 도는 시간 | 2^32 ÷ HZ초(32비트), 2^64 ÷ HZ초(64비트) | 1.4절 |

## A.3 시간 지연 요약

| 방식 | 함수 | 인터럽트 문맥 | 본문 |
|---|---|---|---|
| busy waiting | `while` + `cpu_relax()`, `ndelay()`, `udelay()`, `mdelay()` | 가능 | 2.1절, 2.5절 |
| 양보 | `while` + `schedule()` | 불가 | 2.2절 |
| sleep(조건 + 제한 시간) | `wait_event_timeout()`, `wait_event_interruptible_timeout()` | 불가 | 2.3절 |
| sleep(시간) | `schedule_timeout()`, `ssleep()`, `msleep()`, `msleep_interruptible()`, `usleep_range()` | 불가 | 2.4절, 2.5절 |

## A.4 지연된 작업 API 요약

| 구조 | 만들기 | 예약 | 본문 |
|---|---|---|---|
| 커널 타이머 | `timer_setup()`, `DEFINE_TIMER()` | `add_timer()`, `mod_timer()` | 4.2절 |
| tasklet | `tasklet_setup()`, `DECLARE_TASKLET()` | `tasklet_schedule()` | 5.2절 |
| work item | `DECLARE_WORK()`, `INIT_WORK()` | `schedule_work()`, `queue_work()` | 6.2절 |
| 지연 work item | `DECLARE_DELAYED_WORK()`, `INIT_DELAYED_WORK()` | `schedule_delayed_work()`, `queue_delayed_work()` | 6.4절 |
| local workqueue | `create_workqueue()`, `create_singlethread_workqueue()` | - | 6.6절 |

| 구조 | 종료 코드에서 호출하는 함수 | 본문 |
|---|---|---|
| 커널 타이머 | `del_timer()` 또는 `timer_delete_sync()` | 4.2절, 4.3절 |
| tasklet | `tasklet_kill()` | 5.3절 |
| work item | `cancel_work_sync()` | 6.3절 |
| 지연 work item | `cancel_delayed_work_sync()` | 6.5절 |
| local workqueue | `destroy_workqueue()` | 6.7절 |

## A.5 실습별 핵심 차이

| 실습 | 예약 함수 | 핸들러의 문맥 | 0.3초(0.5초)를 만드는 방법 | 본문 |
|---|---|---|---|---|
| EX12-02 | `add_timer()`, `mod_timer()` | 인터럽트 문맥 | 타이머의 `expires` = `jiffies + HZ/2` | 4.3절 |
| EX12-03 | `tasklet_schedule()` | 인터럽트 문맥 | `mdelay(300)` | 5.3절 |
| EX12-04 | `schedule_work()` | 프로세스 문맥 | `msleep(300)` | 6.3절 |
| EX12-05 | `schedule_delayed_work()` | 프로세스 문맥 | `delay` = `HZ/3` | 6.5절 |
| EX12-06 | `queue_work()` | 프로세스 문맥 | `msleep(300)` | 6.7절 |

# 부록 B. 질문·요청 반영 위치표

강의 노트와 발표 자료에 적힌 질문과 설명 요청이 이 문서의 어디에 반영되었는지 정리한 표이다. 원본 순서는 「장별 원본 대응표」의 번호이다.

| 원본 순서 | 질문·요청 | 반영 위치 | 반영 형태 |
|---|---|---|---|
| 1 | HZ가 크면 더 정밀하니까 항상 좋은 것일까? (발표 자료의 질문) | 1.5절 | [질문 답변], 비교표 |
| 1 | HZ는 CPU 성능에 따라 설정, 높으면 오버헤드 발생? | 1.5절 | [질문 답변]에 포함 |
| 1 | jiffies가 overflow된다면? (발표 자료의 질문) | 1.4절 | 계산표, [주의] |
| 2 | schedule()은 "나를 선점해 달라"는 의미 | 2.2절 | [주의]로 용어 정정 |
| 4 | schedule_timeout 이전에 set_current_state로 상태 설정 | 2.4절 | 본문, [주의] |
| 5 | delay의 정확도와 CPU 사용에 관한 노트 | 2.5절 | 본문 |
| 5 | 시간 지연 함수별로 언제 쓰면 좋은지와 사유를 표로 정리 | 2.6절 | [요청 반영], 표, 그림 2-2 |
| 6 | 표시된 2개는 busy waiting이므로 인터럽트 핸들러에서 사용 가능 | 2.7절 | [핵심], [주의] |
| 7 | 핸들러마다 장단점, 사용 시점, 예를 한 면의 표로 정리 | 3.3절 | [요청 반영], 한 면 비교표 |
| 7 | 급한 순서: 인터럽트 핸들러, tasklet 핸들러, work 핸들러 | 3.1절 | [핵심], 그림 3-1 |
| 추가 요청 | 핸들러는 등록하고 사용해야 한다는 점, 등록부터 실행까지의 과정을 한눈에 | 3.2절 | [핵심], 단계 표, 그림 3-3 |
| 8 | 등록한 CPU에서만 실행되면 캐시 성능이 좋다는 것은 무슨 말? | 4.1절 | [질문 답변], 그림 4-1 |
| 10 | current는 task_struct의 전역 변수 | 4.3절 | [주의]로 내용 정정 |
| 10 | ^= 연산이 if ~ else보다 빠르다 | 4.3절 | [주의]로 내용 정정 |
| 10 | 타이머 핸들러 동작을 누가 시켜 주는가? | 4.3절 | [질문 답변] |
| 10 | 타이머 핸들러를 실행하는 프로세스는? (발표 자료의 질문) | 4.3절 | [질문 답변], 기록 해석표 |
| 11 | tasklet 스케줄이 따로 있다? 스케줄 = 등록? | 5.1절 | [질문 답변] |
| 14 | tasklet 핸들러를 실행하는 프로세스는? (발표 자료의 질문) | 5.3절 | [질문 답변] |
| 17 | work 핸들러를 실행하는 프로세스는? (발표 자료의 질문) | 6.3절, 6.7절 | [질문 답변] |
| 19 | 지연 work item이 더 효율적? SD 카드 부팅 때 사용? | 6.5절 | [질문 답변], 그림 6-2 |
| 19 | global workqueue의 장점과 단점 | 6.2절 | [질문 답변], 표 |
| 20 | bound와 unbound의 캐시 성능과 작업 밀림 | 6.6절 | [질문 답변], 표, 그림 6-3 |

# 부록 C. 표기 정정 목록

원본의 표기와 내용 중 이 문서에서 고쳐 쓴 항목이다.

## C.1 표기 정정

| 원본 표기 | 고친 표기 | 위치 |
|---|---|---|
| taks_struct | `task_struct` | 4.3절 |
| collback | `callback` | 5.2절 |
| 카운터로써 | 카운터이다(자격이 아니라 정의이므로 문장을 바꿨다) | 5.2절 |
| 여유러운 | 여유 있는 | 3.1절 |
| work queue, workqueue 혼용 | workqueue | 6장 |
| 리턴, Return 혼용 | 리턴 | 전체 |
| `__FUNCTION__` | 그대로 두었다. 표준 표기는 `__func__`이며 둘 다 동작한다 | 4.3절 등 |

## C.2 내용 정정

| 원본 내용 | 고친 내용 | 위치 |
|---|---|---|
| jiffies는 부팅 시 0으로 초기화된다 | 초깃값은 0이 아니다. 차이만 의미가 있다 | 1.2절 |
| 64비트 jiffies는 약 3천만 년 후 overflow | HZ 1000 기준 약 5억 8천만 년 | 1.4절 |
| `cpu_relax()`는 대부분 아무 일도 하지 않음 | CPU에 주는 힌트 명령을 실행한다. CPU를 양보하지는 않는다 | 2.1절 |
| 선점 및 인터럽트 비활성 상태라면 jiffies 반복문의 지연이 정확함 | 인터럽트 비활성 상태에서는 jiffies가 멈춰 반복문이 끝나지 않을 수 있다 | 2.1절, 2.7절 |
| schedule()은 "나를 선점해 달라"는 의미 | 자발적인 양보이다. 선점은 비자발적이다 | 2.2절 |
| 커널 타이머를 등록한 CPU가 타이머 핸들러도 실행한다 | 원칙은 맞지만 커널이 타이머를 다른 CPU로 옮길 수 있다 | 4.1절 |
| `del_timer()` | 6.2 이후 `timer_delete()`. 예전 이름은 6.15에서 제거된 것으로 알려져 있다 | 4.2절 |
| 종료 코드의 `del_timer()` | 자기 자신을 다시 예약하는 타이머에는 `timer_delete_sync()`가 필요하다 | 4.3절 |
| current는 task_struct의 전역 변수 | CPU별로 값이 다른 매크로이다 | 4.3절 |
| `^=` 연산이 `if ~ else`보다 빠르다 | 단정할 수 없다. 장점은 간결함이다 | 4.3절 |
| `int schedule_work(...)` | 최근 커널의 리턴형은 `bool`이다 | 6.2절 |
| 0.3초 동안 ON (`HZ/3`) | `HZ/3`은 약 0.33초이다 | 6.5절 |
| `create_workqueue()`: 특정 CPU에 소속된 worker에 의해 처리됨 | CPU마다 worker 풀이 있고, 큐에 넣은 CPU의 worker가 처리한다 | 6.6절 |
| unbound는 작업이 밀리지 않는다 | 보장은 없다. 덜 밀린다 | 6.6절 |

# 부록 D. 용어 사전

| 용어 | 뜻 | 본문 |
|---|---|---|
| BH workqueue | tasklet을 대체하기 위해 커널 6.9에 추가된 workqueue. 핸들러가 인터럽트 문맥에서 실행된다 | 5.4절 |
| bound workqueue | CPU마다 worker 풀을 쓰는 workqueue. 큐에 넣은 CPU에서 실행된다 | 6.6절 |
| busy waiting | CPU를 계속 쓰면서 시간이 지나기를 기다리는 방식 | 2.1절 |
| current | 현재 CPU에서 실행 중인 태스크의 `task_struct` 주소를 돌려주는 매크로 | 4.3절 |
| global workqueue | 커널이 미리 만들어 둔 공용 workqueue | 6.1절 |
| HZ | 1초 동안 타이머 인터럽트가 발생하는 횟수. 커널 빌드 때 정한다 | 1.1절 |
| idle 태스크 | 실행할 태스크가 없을 때 대신 실행되는 태스크. 이름은 `swapper/CPU번호` | 4.3절 |
| interruptible sleep | 시그널을 받으면 깨어나는 sleep 상태 | 2.3절 |
| jiffies | 타이머 인터럽트가 발생할 때마다 1씩 증가하는 카운터 | 1.2절 |
| kworker | worker인 커널 스레드의 이름 | 6.1절 |
| local workqueue | 드라이버가 직접 만들어 혼자 쓰는 workqueue | 6.6절 |
| softirq | 인터럽트 핸들러 직후에 하드웨어 인터럽트를 허용한 채 실행되는 처리 단계. 타이머 핸들러와 tasklet 핸들러가 여기서 실행된다 | 3.1절 |
| tasklet | 인터럽트 핸들러가 남긴 작업을 인터럽트 문맥에서 가급적 빨리 처리하는 구조 | 5.1절 |
| unbound workqueue | worker가 특정 CPU에 묶이지 않은 workqueue | 6.6절 |
| uninterruptible sleep | 시그널을 받아도 깨어나지 않는 sleep 상태 | 2.3절 |
| work item | 실행될 함수(work 핸들러)를 담은 작업 단위 | 6.1절 |
| worker | workqueue에서 work item을 꺼내 실행하는 커널 스레드 | 6.1절 |
| workqueue | work item들을 저장하는 큐 | 6.1절 |
| 대기 큐 | 어떤 사건을 기다리며 잠든 태스크들을 모아 두는 목록 | 2.3절 |
| 비동기 | 코드의 다른 흐름과 무관한 시점에 실행되는 것 | 4.1절 |
| 선점 | 태스크의 뜻과 무관하게 커널이 CPU를 빼앗아 다른 태스크에 주는 것 | 2.2절 |
| 스케줄(tasklet, work item) | 실행을 예약하는 것. 태스크 스케줄러와는 관계가 없다 | 5.1절 |
| 지연 work item | 일정 시간 뒤에 work 핸들러가 실행되는 work item | 6.4절 |
| 캐시 적중, 캐시 미스 | 필요한 데이터가 CPU 캐시에 있는 경우와 없는 경우 | 4.1절 |
| 커널 타이머 | 지정한 시각 이후에 핸들러를 호출해 주는 커널의 기능 | 4.1절 |
| 타이머 인터럽트 | 하드웨어 타이머가 일정한 간격으로 발생시키는 인터럽트 | 1.1절 |
| 틱 | 타이머 인터럽트 사이의 간격. 1/HZ초 | 1.1절 |
| 핸들러 | 커널에 등록해 두면 정해진 시점에 커널이 호출해 주는 함수 | 3장 |

# 부록 E. 근거 자료와 확인하지 못한 항목

## E.1 사실 검토 방법

이 문서는 두 차례 검토했다. 1차 검토에서는 원본과 대조해 누락과 오류를 찾고, 수치를 다시 계산했다. 커널 버전에 따라 바뀌는 내용은 아래 자료와 대조했다. 2차 검토에서는 문장의 흐름, 중복, 입문자가 이해하기 어려운 표현을 고쳤다. 기준 시점은 2026년 12월 8일이다.

## E.2 근거 자료

| 번호 | 자료 | 확인한 내용 |
|---|---|---|
| 1 | 리눅스 커널 메일링 리스트 「make jiffies wrap 5 min after boot」(2003-02) https://lkml.iu.edu/hypermail/linux/kernel/0302.1/1953.html, 관련 질의 https://lore.kernel.org/all/CF80A1E11D28944EA2838FF532D25C3E03324CCB@zuk35exm65.ds.mot.com/T/ | jiffies의 초깃값 `INITIAL_JIFFIES`가 `-300*HZ`에 해당하는 값이며, 넘침 오류를 일찍 드러내기 위한 것임 |
| 2 | 같은 토론의 답글 https://lkml.iu.edu/hypermail/linux/kernel/0302.2/0008.html | HZ 1000일 때 64비트 jiffies가 넘치기까지 약 5억 8천만 년 |
| 3 | 리눅스 커널 문서 「delays - Information on the various kernel delay / sleep mechanisms」(6.12 판) https://docs.kernel.org/6.12/timers/timers-howto.html | delay·sleep 함수의 선택 기준, 10 µs~20 ms에 `usleep_range()` 권장, `fsleep()` |
| 4 | nixpkgs 커밋 설명 https://code.ornl.gov/nix/nixpkgs/-/commit/cb0e7dedce13d32f730b31caa144c2f7d3f347b6 | `del_timer_sync()`가 6.2에서 `timer_delete_sync()`로 바뀌고 예전 이름이 6.15에서 제거됨 |
| 5 | LWN 「The end of tasklets」(2024-02-05) https://lwn.net/Articles/960041, 패치 묶음 https://lore.kernel.org/lkml/Zde7nXVx8oFepINV@redhat.com/T/ | tasklet이 deprecated이며, 대체용 BH workqueue가 6.9를 목표로 추가됨 |
| 6 | 리눅스 커널 메일링 리스트 「[GIT PULL 07/12 for v6.18] workqueue」 https://lkml.iu.edu/hypermail/linux/kernel/2509.3/07572.html, 후속 패치 설명 https://lkml.iu.edu/2510.3/00504.html | `system_wq`를 `system_percpu_wq`로 바꾸는 작업, `WQ_PERCPU` 플래그 추가 |

## E.3 확인하지 못한 항목

다음 항목은 실제 보드나 1차 자료로 확인하지 못했다.

| 항목 | 상태 | 본문 |
|---|---|---|
| 실습 코드의 실제 동작 | 라즈베리파이 5 보드에서 실행해 보지 못했다. 코드는 원본과 대조하고 논리로만 검토했다 | 2.7절, 4.3절, 5.3절, 6.3절, 6.5절, 6.7절 |
| 원본이 사용한 커널 버전 | 원본에 적혀 있지 않다. `del_timer()`를 쓰는 것으로 보아 6.15 이전으로 추정된다 | 4.2절 |
| Raspberry Pi OS 커널의 HZ 값 | 확인하지 못했다. 본문의 계산 예는 250과 1000을 썼다 | 1.5절, 6.5절 |
| `del_timer()` 자체의 제거 시점 | 자료 4는 `del_timer_sync()`에 관한 것이다. `del_timer()`도 같은 시기에 바뀐 것으로 알고 있으나 따로 대조하지 못했다 | 4.2절 |
| `timer_shutdown_sync()`의 도입 버전 | 6.2로 알고 있으나 대조하지 못했다 | 4.3절 |
| `tasklet_setup()`과 새 `DECLARE_TASKLET()`의 도입 버전 | 5.9로 알고 있으나 대조하지 못했다 | 5.2절 |
| SD/MMC 코드의 지연 work item 사용 | 커널 소스와 직접 대조하지 못했다 | 6.5절 |
| EX12-06에서 출력되는 worker 이름 | 실제 보드에서 확인하지 못했다. 예비 스레드 `my_wqd`의 표시 여부도 같다 | 6.7절 |
| 과제 설명의 LED1, LED2 | 11과의 회로에는 LED가 하나이다. 두 번째 LED의 연결은 원본에 없다 | 4.3절 |
| 실행 기록의 줄 앞 숫자 | 원본 화면의 `4,698,18029153178,-;` 형태는 커널 메시지 장치의 원시 형식으로 보인다. 본문에서는 생략했다 | 4.3절 |
