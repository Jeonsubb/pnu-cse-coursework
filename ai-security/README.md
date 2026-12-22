# 인공지능보안 (2026-1)

PyTorch/TensorFlow로 진행한 AI 모델 공격·방어 실습 노트북입니다. 실행 결과(출력)는 그대로 남겨 두었습니다.

| 노트북 | 내용 |
|---|---|
| `01_fgsm_pgd` | 사전학습 ImageNet 분류기에 FGSM, PGD 적대적 예제 생성 후 ε별 분류 결과 비교 |
| `02_adversarial_training` | MNIST SmallCNN에 PGD-AT, TRADES, MART 적대적 학습. clean 정확도와 PGD robust 정확도 비교 |
| `03_backdoor_attack_defense` | CIFAR-10에 트리거 삽입 데이터 포이즈닝 백도어, clean 정확도와 공격 성공률(ASR) 측정, 활성값 분석 기반 탐지 |
| `04_membership_inference_attack` | CIFAR-10 모델의 confidence 기반 멤버십 추론 공격, 차등 프라이버시(DP) 학습 적용 전후 비교 |
| `05_federated_learning_attack` | 연합학습 환경 LeNet의 그래디언트로 입력 이미지를 복원하는 그래디언트 유출(DLG) 공격 |

## reports
- `03_backdoor_attack_defense.pdf`, `04_membership_inference_attack.pdf`, `05_federated_learning_attack.pdf`: 실험 결과 보고서
