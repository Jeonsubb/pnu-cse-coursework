package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;
import java.time.LocalDate;

/**
 * 납품(운송) 정보를 관리하는 엔티티 클래스입니다.
 * 발주(Purchase Order)에 따른 물품 배송 이력, 운송 수단, 도착 상태 등을 저장합니다.
 * 이 정보는 탄소 배출량 계산(운송 거리/수단) 및 공급업체 지연율 분석에 활용됩니다.
 */
@Entity
@Data
@Table(name = "DELIVERY")
public class Delivery {

    // 기본키(PK): 배송 ID, 자동 증가(Identity) 전략 사용
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    @Column(name = "deliveryid")
    private Integer deliveryId;

    // --- Getter 메소드: 외부에서 필드 값을 조회할 때 사용 ---
    public Integer getDeliveryId() {
        return deliveryId;
    }

    public LocalDate getArrivalDate() {
        return arrivalDate;
    }

    public String getTransportMode() {
        return transportMode;
    }

    public Double getDistance() {
        return distance;
    }

    public String getStatus() {
        return status;
    }

    public Integer getPoId() {
        return poId;
    }

    // --- Setter 메소드: 외부에서 필드 값을 변경/설정할 때 사용 ---
    public void setDeliveryId(Integer deliveryId) {
        this.deliveryId = deliveryId;
    }

    public void setArrivalDate(LocalDate arrivalDate) {
        this.arrivalDate = arrivalDate;
    }

    public void setTransportMode(String transportMode) {
        this.transportMode = transportMode;
    }

    public void setDistance(Double distance) {
        this.distance = distance;
    }

    public void setStatus(String status) {
        this.status = status;
    }

    public void setPoId(Integer poId) {
        this.poId = poId;
    }

    // --- 필드 변수 선언 (DB 컬럼 매핑) ---

    // 도착 일자: 납품 지연 여부를 판단하는 기준이 됨
    @Column(name = "arrivaldate")
    private LocalDate arrivalDate;

    // 운송 수단 (예: Truck, Ship, Train) - 탄소 배출 계수 적용 시 사용
    @Column(name = "transportmode")
    private String transportMode;

    // 운송 거리 (km) - 탄소 배출량(거리 x 무게 x 계수) 계산에 필수
    private Double distance;

    // 배송 상태 (예: '정상', '지연', '배송중') - 공급업체 리포트의 지연율 계산에 사용
    private String status;

    // 참조하는 발주서 ID (FK) - 어떤 주문에 대한 배송인지 연결
    @Column(name = "po_id")
    private Integer poId;
}