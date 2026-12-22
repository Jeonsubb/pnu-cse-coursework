# 운영체제 xv6 프로젝트 (2025-1)

MIT [xv6-public](https://github.com/mit-pdos/xv6-public) (x86) 위에서 진행한 과제입니다. 각 폴더에는 원본 xv6에서 **수정하거나 새로 만든 파일만** 들어 있습니다. 빌드하려면 xv6-public을 받은 뒤 해당 파일을 덮어쓰고 `make qemu-nox`를 실행하면 됩니다.

| 폴더 | 내용 | 주요 파일 |
|---|---|---|
| `project1` | `getppid()` 시스템 콜 추가 (syscall 번호 등록, 커널 핸들러, 유저 래퍼) | `sysproc.c`, `syscall.c`, `usys.S`, `getppidtest.c` |
| `project2` | nice 값(0~40) 기반 우선순위 스케줄러. `setnice`/`getnice`/`yield` 시스템 콜, fork 시 nice 상속, 같은 nice끼리는 먼저 runnable 된 순서(FIFO) | `proc.c`, `proc.h`, `sysproc.c`, `test1~5.c` |
| `project3` | 스택 자동 확장. exec에서 스택 아래 가드 페이지를 두고, 페이지 폴트(`T_PGFLT`)가 허용 범위(최대 4페이지) 안이면 새 페이지를 할당해 스택을 늘림. fork 시 스택 영역 복사, `freemem` 시스템 콜 | `trap.c`, `vm.c`, `exec.c`, `kalloc.c`, `test5.c` |

## reports
- `project3_stack_growth.pdf`: 스택 자동 확장 설계와 구현, 테스트 결과
