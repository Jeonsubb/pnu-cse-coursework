# 인터넷과웹기초 (2021-1)

1학년 때 만든 코로나19 정보 웹 프로젝트입니다. 공공데이터 Open API 두 개를 붙였습니다.

| 폴더 | 내용 |
|---|---|
| `corona_flask` | Flask. 공공데이터포털 코로나19 감염 현황 API(XML)를 `xmltodict`로 바꿔 오늘 값이 없으면 전날 값으로 다시 조회 |
| `corona_tpcd` | 같은 API로 만든 다른 화면 버전 |
| `corona_node` | Node.js(Express) + jQuery. 예방접종센터 조회 API |
| `corona.html` | 메인 페이지 |
| `reports/` | 중간·최종 보고서 |

API 키는 지웠습니다. 실행하려면 공공데이터포털에서 키를 받아 `DATA_GO_KR_SERVICE_KEY` 환경변수나 `YOUR_SERVICE_KEY` 자리에 넣으면 됩니다.
