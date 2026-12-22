# AI프로그래밍 (2024-2)

## search-tool
수치 최적화와 순회 외판원 문제(TSP)를 같은 인터페이스로 푸는 탐색 도구입니다. 과제가 진행되면서 기능을 하나씩 붙였습니다 (HW7 → HW10).

- `problem.py`: `Numeric`(Convex, Ackley, Griewank 함수), `Tsp`(도시 30/50/100개) 문제 정의
- `optimizer.py`: Steepest Ascent, First-Choice, Stochastic 언덕 오르기, Gradient Descent, 랜덤 재시작, Simulated Annealing
- `main.py`: 문제와 알고리즘을 고르고 여러 번 실험해 평균 성능 출력
- `experiments/`: 알고리즘·파라미터별 실험 노트북

```bash
python main.py
```
