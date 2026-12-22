package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;
import java.time.LocalDate;

/**
 * 조선소(Shipyard) 정보를 관리하는 엔티티 클래스입니다.
 * 선박 건조 프로젝트(Ship Project)가 실제로 수행되는 물리적 장소(Production Site)를 정의합니다.
 *
 * [SCM 관점의 역할]
 * 부품이 최종적으로 도착해야 하는 목적지(Destination)이며,
 * 'Region(지역)' 정보는 물류 경로 최적화 및 운송 탄소 배출량 계산 시 거리 산정의 기준이 됩니다.
 */
@Entity
@Data
@Table(name = "SHIPYARD")
public class Shipyard {

    // 기본키(PK): 조선소 ID (자동 생성)
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    @Column(name = "shipyardid") // PostgreSQL 컬럼명과 매핑
    private Integer shipyardId;

    // 조선소 명칭 (예: Geoje Shipyard, Ulsan Shipyard)
    private String name;

    // 위치한 지역 (예: Asia, Europe, Busan) - 물류 거리 계산의 기준
    private String region;

    // 본사 명칭 (예: HD Hyundai, Samsung Heavy Industries)
    @Column(name = "hq_name")
    private String hqName;

    // 설립일 - 기업 연혁 정보 관리
    @Column(name = "foundeddate")
    private LocalDate foundedDate;

    // --- Setter 메소드 ---
    public void setShipyardId(Integer shipyardId) {
        this.shipyardId = shipyardId;
    }

    public void setName(String name) {
        this.name = name;
    }

    public void setRegion(String region) {
        this.region = region;
    }

    public void setHqName(String hqName) {
        this.hqName = hqName;
    }

    public void setFoundedDate(LocalDate foundedDate) {
        this.foundedDate = foundedDate;
    }

    // --- Getter 메소드 ---
    public Integer getShipyardId() {
        return shipyardId;
    }

    public String getName() {
        return name;
    }

    public String getRegion() {
        return region;
    }

    public String getHqName() {
        return hqName;
    }

    public LocalDate getFoundedDate() {
        return foundedDate;
    }
}