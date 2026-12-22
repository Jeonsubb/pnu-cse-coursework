package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;

/**
 * SCM 시스템의 사용자(Users) 정보를 관리하는 엔티티 클래스입니다.
 * 시스템에 접근하는 엔지니어, 관리자 등의 계정 정보를 저장합니다.
 *
 * [보안 및 책임 소재]
 * 발주(Purchase Order) 생성 시 '누가' 발주했는지 기록(EngineerName)하거나,
 * 시스템 메뉴 접근 권한(Role)을 제어하는 기준 데이터로 활용됩니다.
 */
@Entity
@Data
@Table(name = "USERS")
public class Users {

    // 기본키(PK): 사용자 ID (자동 생성)
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    @Column(name = "userid")
    private Integer userId;

    // 사용자 실명 - 업무 이력 추적 시 사용됨
    private String name;

    // 연락처(이메일) - 알림 전송 등을 위한 예비 필드
    private String email;

    // 소속 (예: 자재팀, 구매팀, 생산관리팀)
    private String affiliation; // 소속

    // [권한 관리] 역할 유형 (예: 'Engineer', 'Manager')
    // Engineer: 발주 등록 및 수정 가능
    // Manager: 대시보드 조회 및 승인 권한 보유
    @Column(name = "roletype")
    private String roleType; // Engineer, Manager 등
}