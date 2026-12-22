//node:http 모듈에서 createServer 함수를 가져옵니다.
//이 함수는 HTTP 서버 객체를 생성합니다.
const { createServer } = require('node:http');

//node:os 모듈을 가져옵니다.
//이 모듈은 운영체제와 관련된 메서드들을 제공하며 지금은 호스트 이름을 가져오기 위해 사용합니다.
const os = require('node:os');

//서버가 수신 대기할 IP 주소를 정의합니다.
//0.0.0.0으로 설정하면, 로컬호스트와 외부 네트워크의 모든 IP를 통한 접속을 허용합니다. ->도커 컨테이너 외부 접속 시 유용
const hostname = '0.0.0.0';

//서버가 사용할 포트 번호를 지정합니다.
//3000으로 포트번호를 설정하여 3000번 포트로 들어오는 요청을 처리하게 됩니다.
const port = 3000;

//HTTP 서버를 생성합니다.
//req는 클라이언트의 요청 정보를 담고 있고 res는 클라이언트에게 보낼 응답을 가지고 있는 객체입니다.
const server = createServer((req, res) => {
  //HTTP 응답 상태 코드를 200으로 설정합니다. -> 200은 성공을 의미
  res.statusCode = 200;
  
  //응답 헤더의 Content-Type을 설정하여, 클라이언트에게 응답 본문이 일반 텍스트이고, UTF-8 인코딩을 사용함을 알려줍니다.
  res.setHeader('Content-Type', 'text/plain; charset=utf-8');
  
  //응답 본문을 작성하고 응답을 종료합니다.
  //os.hostname()을 통해 서버의 이름을 가져오고, 변수 port의 값을 사용한 문자열을 만들어 클라이언트 화면에 출력합니다.
  res.end(`Hostname: ${os.hostname()}\nPort: ${port}\n`);
});

//지정된 포트와 호스트에서 서버를 시작하고 들어오는 연결을 수신 대기합니다.
//서버가 성공적으로 시작되면 콜백 함수가 실행됩니다.
server.listen(port, hostname, () => {
  //서버가 잘 구동되었음을 터미널 콘솔에 출력하여 확인할 수 있게 합니다.
  console.log(`Server running at http://${hostname}:${port}/`);
});