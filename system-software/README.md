# 시스템소프트웨어 (2025-1)

CS:APP 랩 과제입니다. 학생마다 받은 바이너리(bomb, target)가 다르기 때문에 정답 문자열은 제가 받은 바이너리 기준입니다.

| 폴더 | 내용 |
|---|---|
| `bomblab` | gdb와 objdump로 x86-64 바이너리를 분석해 phase 1~6 폭탄 해제 |
| `attacklab` | 버퍼 오버플로 공격. Phase 1~3은 CTARGET에 대한 코드 인젝션(리턴 주소 덮어쓰기, 쿠키 인자 전달, 문자열 인자 전달), Phase 4~5는 RTARGET에 대한 ROP 가젯 체인. `exploits/phaseN.txt`는 hex2raw 입력 |
| `cachelab` | `csim.c`: valgrind 트레이스를 읽는 LRU 캐시 시뮬레이터 (s, E, b 파라미터). `trans.c`: 캐시 미스를 줄이는 블록 단위 행렬 전치 (32x32, 64x64, 61x67) |

각 폴더의 `report.pdf`에 분석 과정을 적어 두었습니다.
