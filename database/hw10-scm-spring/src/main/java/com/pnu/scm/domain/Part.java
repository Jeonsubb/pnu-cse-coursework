package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;

/**
 * 선박 건조에 필요한 부품(Part)의 기준 정보를 관리하는 엔티티 클래스입니다.
 * 부품의 기본 사양(Spec)뿐만 아니라, 친환경 SCM 구축을 위한 '탄소 배출 계수'를 포함하고 있습니다.
 */
@Entity
@Data
@Table(name = "PART")
public class Part {

    // 기본키(PK): 부품 ID (자동 생성)
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    @Column(name = "partid")
    private Integer partId;

    // 부품 명칭 (예: Propeller, Engine Valve)
    private String name;

    // 부품 규격 및 상세 사양
    private String spec;

    // 단위 (예: EA, SET, KG)
    private String unit;

    // [핵심 필드] 탄소 배출 계수 (Carbon Emission Factor)
    // 기능 1(탄소 리포트)에서 배출량을 산출할 때, 이 계수와 수량을 곱하여 계산합니다.
    @Column(name = "carbonfactor")
    private Double carbonFactor;

    // --- Setter 메소드 ---
    public void setPartId(Integer partId) {
        this.partId = partId;
    }

    public void setName(String name) {
        this.name = name;
    }

    public void setSpec(String spec) {
        this.spec = spec;
    }

    public void setUnit(String unit) {
        this.unit = unit;
    }

    public void setCarbonFactor(Double carbonFactor) {
        this.carbonFactor = carbonFactor;
    }

    // --- Getter 메소드 ---
    public Integer getPartId() {
        return partId;
    }

    public String getName() {
        return name;
    }

    public String getSpec() {
        return spec;
    }

    public String getUnit() {
        return unit;
    }

    public Double getCarbonFactor() {
        return carbonFactor;
    }
}