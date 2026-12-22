package com.pnu.scm;

import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.boot.CommandLineRunner;
import org.springframework.boot.SpringApplication;
import org.springframework.boot.autoconfigure.SpringBootApplication;
import org.springframework.context.annotation.Bean;
import javax.sql.DataSource;
import java.sql.Connection;

/**
 * [Main Class] 탄소중립 스마트 SCM 시스템 애플리케이션
 * Spring Boot 프레임워크의 진입점(Entry Point)이며,
 * 애플리케이션 구동 시 초기 설정 확인 및 DB 연결 상태 점검을 수행합니다.
 */
@SpringBootApplication
public class ScmApplication {

	// [로깅 설정] 애플리케이션 생명주기(Lifecycle) 추적을 위한 Logger
	private static final Logger log = LoggerFactory.getLogger(ScmApplication.class);

	public static void main(String[] args) {
		SpringApplication.run(ScmApplication.class, args);

		// [Log] 시스템 부팅 완료 로그 (System Startup)
		log.info("!!!!!! [System Startup] SCM Application has started successfully.");
	}

	/**
	 * [기능 4] DB 연결 상태 자동 점검 (Health Check)
	 * CommandLineRunner 인터페이스를 구현하여, 애플리케이션이 실행된 직후 자동으로 실행됩니다.
	 * * [구현 목적]
	 * 개발 단계에서 빈번하게 발생하는 DB 접속 정보(URL, ID/PW) 오류를
	 * 서버 시작 시점에 즉시 로그로 확인하여 디버깅 시간을 단축하기 위함입니다.
	 */
	@Bean
	public CommandLineRunner checkDbConnection(DataSource dataSource) {
		return args -> {
			try (Connection conn = dataSource.getConnection()) {
				// [Log] DB 접속 성공 시 연결된 URL 정보 출력
				log.info("!!!!!! [DB Connection Success] Connected to URL: {}", conn.getMetaData().getURL());
			} catch (Exception e) {
				// [Log] DB 접속 실패 시 에러 로그 출력 (Stack Trace 포함)
				log.error("!!!!!! [DB Connection Failed] Please check your database configuration!", e);
			}
		};
	}
}