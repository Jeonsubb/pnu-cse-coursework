package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;
import java.time.LocalDate;

/**
 * 선박 건조 프로젝트(Ship Project) 정보를 관리하는 엔티티 클래스입니다.
 * SCM 시스템의 최상위 개념으로, 사용자는 이 프로젝트 단위로 비용과 탄소 배출량을 조회합니다.
 *
 * [데이터 구조]
 * 모든 발주(PurchaseOrder)는 특정 프로젝트(ProjectID)에 귀속되며,
 * 이를 통해 프로젝트별 원가 분석 및 공정 현황 파악이 가능합니다.
 */
@Entity
@Data
@Table(name = "SHIP_PROJECT")
public class ShipProject {

    // 기본키(PK): 프로젝트 ID (자동 생성)
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    @Column(name = "projectid")
    private Integer projectId;

    // 선박명 (예: Apollo-1, Zeus-X)
    @Column(name = "shipname")
    private String shipName;

    // 선종 (예: LNG Carrier, Container Ship) - 선종에 따라 필요 부품이 달라짐
    @Column(name = "shiptype")
    private String shipType;

    // 계약 일자
    @Column(name = "contractdate")
    private LocalDate contractDate;

    // 인도 예정일 (Delivery Date) - SCM 일정 관리의 기준점(Deadline)
    @Column(name = "deliverydate")
    private LocalDate deliveryDate;

    // 프로젝트 진행 상태 (예: 'Contracted', 'Under Construction', 'Delivered')
    private String status;

    // [외래키] 조선소 ID - 해당 선박을 건조하는 야드(Yard) 위치 식별
    // JPA 연관관계 매핑(@ManyToOne) 대신, 성능 최적화와 단순화를 위해 ID 값만 저장
    @Column(name = "shipyardid")
    private Integer shipyardId;

    // --- Getter 메소드 ---

    public String getShipName() {
        return shipName;
    }

    public String getShipType() {
        return shipType;
    }

    public LocalDate getContractDate() {
        return contractDate;
    }

    public LocalDate getDeliveryDate() {
        return deliveryDate;
    }

    public String getStatus() {
        return status;
    }

    public Integer getShipyardId() {
        return shipyardId;
    }

    // 프로젝트 ID 조회 메소드
    public Integer getProjectId() {
        return this.projectId;
    }
}