# 컴퓨터네트워크 (2025-2)

[Switchyard](https://github.com/jsommers/switchyard)와 Mininet 위에서 L2/L3 장비를 직접 구현한 실습과, C 소켓 프로그래밍 과제입니다.
조교가 제공한 테스트 시나리오(`*_tests*.py`), `start_mininet.py`, 공통 모듈은 제외했습니다.

| 폴더 | 내용 |
|---|---|
| `hw3-mininet-topology` | Mininet 커스텀 토폴로지 (스위치 2개·호스트 4개, 스위치 5개·호스트 4개) |
| `lab1-hub` | 받은 프레임을 들어온 포트를 제외한 모든 포트로 내보내는 허브 |
| `lab2-learning-switch` | 러닝 스위치 4단계: 기본 MAC 학습 → 타임아웃 만료 → LRU 교체 → 트래픽 양(LTV) 기준 교체 |
| `lab3-arp` | 라우터 ARP 처리: ARP 패킷 모니터링, 자기 인터페이스 IP에 대한 ARP Reply, ARP 캐시 |
| `lab4-ipv4-router` | 포워딩 테이블 최장 접두사 일치(LPM), 다음 홉 MAC을 ARP로 구한 뒤 패킷 전달, ICMP Echo Reply |
| `socket-1` | TCP 에코 서버·클라이언트, 송수신 순서가 정해진 대화, 시간 조회·파일 전송을 같이 처리하는 멀티 서비스 서버 |
| `socket-2` | `fork()` + `SIGCHLD` 처리로 좀비 프로세스를 막는 동시 접속 서버, `select()` 기반 3인 채팅 서버 |

실행 (Switchyard 환경):

```bash
swyard -t <테스트시나리오>.py myswitch-3-LRU.py   # 테스트
swyard myrouter_icmp.py                          # Mininet 노드에서 실행
```

알려진 한계: ARP 응답을 기다리는 동안 다른 패킷 처리가 멈추는 구조이고, ARP 요청을 모든 인터페이스로 보냅니다. TTL 만료 시 ICMP Time Exceeded 없이 버립니다.

## reports
과제별 보고서입니다. HW2는 Mininet 안에서 ping(ICMP), TCP 연결(SYN), HTTP 요청을 Wireshark로 캡처해 분석한 내용입니다.

| 파일 | 내용 |
|---|---|
| `hw2_wireshark.pdf` | Mininet + Wireshark 패킷 캡처 분석 |
| `hw3_mininet.pdf` | Mininet 기본 명령과 커스텀 토폴로지 |
| `hw4_switchyard_hub.pdf` ~ `hw7_router_forwarding_icmp.pdf` | 허브, 러닝 스위치, 라우터 ARP, 포워딩·ICMP 구현 설명과 테스트 결과 |
| `hw8_socket_programming_1.pdf`, `hw9_socket_programming_2.pdf` | 소켓 과제 문제와 풀이 |
