package com.pnu.scm.exception;

import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.dao.DataIntegrityViolationException;
import org.springframework.ui.Model;
import org.springframework.web.bind.annotation.ControllerAdvice;
import org.springframework.web.bind.annotation.ExceptionHandler;

import java.sql.SQLException;

/**
 * [기능 4] 시스템 전역 예외 처리기 (Global Exception Handler)
 * 모든 컨트롤러(Controller) 실행 중 발생하는 예외를 가로채서 일괄 처리하는 클래스입니다.
 *
 * [구현 목적]
 * 1. 예외 발생 시 '화이트 라벨(White Label)' 오류 페이지 대신, 사용자 친화적인 안내 페이지(error_global)를 제공합니다.
 * 2. SLF4J를 통해 서버 콘솔에는 상세한 디버깅 정보(Log)를 남겨 유지보수성을 높입니다.
 */
@ControllerAdvice // 모든 컨트롤러에 공통적으로 적용되는 설정을 정의
public class GlobalExceptionHandler {

    // [로깅 설정] 에러 추적을 위한 SLF4J Logger 인스턴스 생성
    private static final Logger log = LoggerFactory.getLogger(GlobalExceptionHandler.class);

    /**
     * 1. DB 무결성 제약조건 위반 예외 처리 (DataIntegrityViolationException)
     * [발생 원인]
     * - 중복된 PK 값을 삽입하려고 할 때 (Duplicate Key)
     * - 다른 테이블에서 참조 중인 데이터를 삭제하려고 할 때 (Foreign Key Constraint)
     */
    @ExceptionHandler(DataIntegrityViolationException.class)
    public String handleDataIntegrityViolation(DataIntegrityViolationException e, Model model) {
        // [Log Update] 개발자 분석용 로그는 영어로 기록 (국제화/호환성 고려)
        log.error("!!!!!!!!!!!!!! [DB Constraint Violation] Details: ", e);

        // 사용자에게는 이해하기 쉬운 한글 메시지로 변환하여 전달
        model.addAttribute("errorMessage", "데이터 처리 중 문제가 발생했습니다. (참조 무결성 또는 중복 데이터 오류)");
        model.addAttribute("errorDetail", "삭제하려는 데이터가 다른 곳에서 사용 중이거나, 잘못된 ID를 입력했을 수 있습니다.");

        return "error_global"; // src/main/resources/templates/error_global.html 로 이동
    }

    /**
     * 2. SQL 실행 오류 및 DB 연결 실패 처리 (SQLException)
     * [발생 원인]
     * - SQL 문법 오류 (Syntax Error)
     * - 데이터베이스 서버 다운 또는 접속 정보 불일치
     */
    @ExceptionHandler({SQLException.class})
    public String handleSQLException(SQLException e, Model model) {
        log.error("!!!!!!!!!!!!!! [DB Connection/SQL Error] Details: ", e);

        model.addAttribute("errorMessage", "데이터베이스 연결에 실패했거나 쿼리 오류가 발생했습니다.");
        model.addAttribute("errorDetail", "DB 서버가 켜져 있는지 확인해주세요.");

        return "error_global";
    }

    /**
     * 3. 그 외 예상치 못한 모든 시스템 오류 처리 (Exception)
     * [발생 원인]
     * - NullPointerException, IllegalArgumentException 등 코드 로직상의 버그
     */
    @ExceptionHandler(Exception.class)
    public String handleAllExceptions(Exception e, Model model) {
        log.error("!!!!!!!!!!!!!! [Unknown System Error] Details: ", e);

        model.addAttribute("errorMessage", "시스템 처리 중 예기치 않은 오류가 발생했습니다.");
        model.addAttribute("errorDetail", e.getMessage());

        return "error_global";
    }
}