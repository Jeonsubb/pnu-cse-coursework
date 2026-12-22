package com.pnu.scm.domain;

import lombok.Data;

/**
 * 공급업체 통계 정보를 전송하기 위한 DTO (Data Transfer Object) 클래스입니다.
 * * [설계 의도]
 * Entity(Supplier)는 DB 테이블 구조와 동일해야 하지만,
 * 리포트 화면(View)에서는 단순 업체 정보뿐만 아니라 '계산된 통계 값(총 발주액, 지연율)'이 함께 필요합니다.
 * 이를 위해 Entity와 통계 데이터를 하나로 합쳐서 운반하는 전용 객체를 설계하였습니다.
 */
@Data
public class SupplierStatDto {

    // 기본 업체 정보 (Supplier Entity에서 가져옴)
    private Integer supplierId;
    private String name;
    private String country;

    // ESG 등급 - 리포트 필터링 및 평가의 기준 데이터
    private String esgGrade;

    // [요구사항 1] 주요 항목: 총 발주 금액 (Total Order Amount)
    // - 해당 업체에 발주한 모든 건의 금액 합계 (SUM)
    private Long totalOrderAmount;

    // [요구사항 1] 주요 항목: 납품 지연율 (Delay Rate)
    // - 전체 납품 건수 대비 지연된 건수의 비율 (%)
    private Double delayRate;

    // --- 생성자 (Constructor) ---
    // Service 계층에서 계산된 결과와 Entity 정보를 받아 DTO를 생성하는 역할
    public SupplierStatDto(Supplier s, Long totalAmount, Double delayRate) {
        this.supplierId = s.getSupplierId();
        this.name = s.getName();
        this.country = s.getCountry();
        this.esgGrade = s.getEsgGrade();

        // Null Safety 처리: 발주 이력이 없는 경우 금액을 0으로 초기화하여 에러 방지
        this.totalOrderAmount = (totalAmount == null) ? 0L : totalAmount;
        this.delayRate = delayRate;
    }

    // --- Setter 메소드 ---
    public void setSupplierId(Integer supplierId) {
        this.supplierId = supplierId;
    }

    public void setName(String name) {
        this.name = name;
    }

    public void setCountry(String country) {
        this.country = country;
    }

    public void setEsgGrade(String esgGrade) {
        this.esgGrade = esgGrade;
    }

    public void setTotalOrderAmount(Long totalOrderAmount) {
        this.totalOrderAmount = totalOrderAmount;
    }

    public void setDelayRate(Double delayRate) {
        this.delayRate = delayRate;
    }

    // --- Getter 메소드 ---
    public Integer getSupplierId() {
        return supplierId;
    }

    public String getName() {
        return name;
    }

    public String getCountry() {
        return country;
    }

    public String getEsgGrade() {
        return esgGrade;
    }

    public Long getTotalOrderAmount() {
        return totalOrderAmount;
    }

    public Double getDelayRate() {
        return delayRate;
    }
}