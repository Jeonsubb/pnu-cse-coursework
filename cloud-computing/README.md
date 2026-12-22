# 클라우드컴퓨팅 (2026-1)

| 폴더 | 내용 |
|---|---|
| `hw1-vbox-autoscale` | VirtualBox 수평 확장 실습. 게스트 VM의 `cpu_brd.py`가 CPU 사용률을 공유 폴더에 기록하고, 호스트의 `autoscale.ps1`이 최근 5초 평균이 70%를 넘으면 템플릿 VM을 복제해 headless로 띄움. `stress.py`로 부하 생성 |
| `hw2-docker` | Node.js 샘플 서버 Dockerfile, Traefik 리버스 프록시 + whoami 서비스를 묶은 Docker Compose |

## reports
| 파일 | 내용 |
|---|---|
| `hw1_virtualbox.pdf` | VirtualBox VM 구성과 오토스케일 실습 |
| `hw2_docker.pdf` | Docker 이미지·컨테이너, Compose, Traefik |
| `hw3_public_cloud_sla.pdf` | 퍼블릭 클라우드 서비스와 SLA 비교 |
| `hw4_azure_1.pdf`, `hw5_azure_2.pdf` | Microsoft Azure 실습 |
| `hw6_devstack_partial.pdf` | DevStack(OpenStack) 설치 시도. 끝까지 완료하지 못한 부분 제출본 |
