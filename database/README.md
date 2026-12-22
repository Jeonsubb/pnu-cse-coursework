# 데이터베이스 (2025-2)

## hw10-scm-spring
조선소 부품 공급망(SCM)을 가정한 데이터베이스 프로그래밍 과제입니다. 앞선 과제(HW9)에서 설계한 스키마를 Spring Boot + JPA로 연결했습니다.

- 도메인: 공급업체, 부품·카탈로그, 발주(PurchaseOrder/POLine), 납품(Delivery), 창고·재고, 선박 프로젝트, 탄소 배출 기록
- 발주 처리(`OrderService`): 발주 생성과 재고 반영을 하나의 트랜잭션으로 묶고 `READ_COMMITTED`, 예외 시 전체 롤백
- 조회 화면(`SupplierService`, `DashboardService`): 읽기 전용 트랜잭션, 공급업체별 통계 DTO, 대시보드
- 화면: Thymeleaf (공급업체 목록·상세, 발주 폼, 대시보드)
- 트랜잭션 로그를 DEBUG로 켜서 커밋·롤백 흐름을 확인

실행:

```bash
export DB_PASSWORD=<로컬 PostgreSQL 비밀번호>
./mvnw spring-boot:run
```

DB 접속 정보는 `src/main/resources/application.properties`에 있고 비밀번호는 환경변수로 받도록 바꿔 두었습니다.

## reports
PostgreSQL로 진행한 SQL 실습 보고서입니다.

| 파일 | 내용 |
|---|---|
| `hw2_relational_algebra.pdf` | 관계 대수 |
| `hw3_sql_basics.pdf` | 기본 SQL 질의 |
| `hw4_subquery_view.pdf` | 서브쿼리와 뷰 |
| `hw5_transaction.pdf` | 트랜잭션, 격리 수준별 동작 확인 |
| `hw6_authorization.pdf` | 권한 부여·회수 (GRANT, REVOKE, ROLE) |
| `hw7_index.pdf` | 인덱스 생성 전후 실행 계획 비교 |
| `hw8_db_programming_transaction.pdf` | 애플리케이션에서의 트랜잭션 처리 |
| `hw9_modeling.pdf` | ER 모델링과 스키마 설계 (HW10 앱의 스키마) |
| `hw10_scm_app.pdf` | HW10 SCM 웹앱 보고서 |
