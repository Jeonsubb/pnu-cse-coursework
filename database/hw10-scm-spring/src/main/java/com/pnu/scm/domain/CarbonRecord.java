package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;
import java.time.LocalDate;

/**
 * 탄소 배출 기록(Carbon Record)을 관리하는 엔티티 클래스입니다.
 * 운송, 보관, 생산 등 공급망 각 단계에서 발생하는 탄소 배출량을 저장합니다.
 */
@Entity
@Data // Lombok을 사용하여 기본적인 메서드 자동 생성
@Table(name = "CARBON_RECORD") // DB의 CARBON_RECORD 테이블과 매핑
public class CarbonRecord {

    // 기본키(PK) 설정: DB에서 자동으로 번호를 생성(Auto Increment)
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    @Column(name = "recordid")
    private Integer recordId;

    // --- Setter 메소드 (값을 설정할 때 사용) ---
    public void setRecordId(Integer recordId) {
        this.recordId = recordId;
    }

    public void setType(String type) {
        this.type = type;
    }

    public void setAmountCo2e(Double amountCo2e) {
        this.amountCo2e = amountCo2e;
    }

    public void setStandard(String standard) {
        this.standard = standard;
    }

    public void setRecordDate(LocalDate recordDate) {
        this.recordDate = recordDate;
    }

    public void setRefId(Integer refId) {
        this.refId = refId;
    }

    // --- Getter 메소드 (값을 가져올 때 사용) ---
    public Integer getRecordId() {
        return recordId;
    }

    public String getType() {
        return type;
    }

    public Double getAmountCo2e() {
        return amountCo2e;
    }

    public String getStandard() {
        return standard;
    }

    public LocalDate getRecordDate() {
        return recordDate;
    }

    public Integer getRefId() {
        return refId;
    }

    // --- 필드 변수 선언 ---

    // 배출 유형 구분 (예: '운송', '보관', '생산')
    private String type;

    // 탄소 배출량 수치 (실수형) - DB 컬럼명 amountco2e와 매핑
    @Column(name = "amountco2e")
    private Double amountCo2e;

    // 배출량 산정 기준 (예: GHG Protocol, ISO-14001)
    private String standard;

    // 기록 일자 - DB 컬럼명 recorddate와 매핑
    @Column(name = "recorddate")
    private LocalDate recordDate;

    // [참조 ID]
    // Type이 '운송'이면 DeliveryID, '보관'이면 ProjectID 등을 저장함.
    // 유연한 구조를 위해 물리적 외래키(FK)를 걸지 않고 논리적으로 연결함.
    @Column(name = "ref_id")
    private Integer refId;
}