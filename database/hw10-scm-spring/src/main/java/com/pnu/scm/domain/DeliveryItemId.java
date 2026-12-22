package com.pnu.scm.domain;

import lombok.Data;
import java.io.Serializable;

/**
 * DeliveryItem 엔티티의 '복합키(Composite Key)'를 정의하는 식별자 클래스입니다.
 * * [구현 배경]
 * DeliveryItem 테이블은 3개의 컬럼(DeliveryID, PO_ID, LineNo)이 결합되어야 유일한 식별자가 됩니다.
 * JPA 표준 스펙에 따라, 복합키를 매핑하기 위해서는 이처럼 별도의 ID 클래스를 정의하고
 * 반드시 Serializable 인터페이스를 구현해야 합니다.
 */
@Data
public class DeliveryItemId implements Serializable {

    // 복합키 구성 요소 1: 납품 ID
    private Integer deliveryId;

    // 복합키 구성 요소 2: 발주 ID
    private Integer poId;

    // 복합키 구성 요소 3: 발주 항목 번호
    private Integer lineNo;

    // JPA 엔티티 매핑을 위해 필수적인 기본 생성자 (No-args Constructor)
    public DeliveryItemId() {}

    // 비즈니스 로직에서 키 객체를 쉽게 생성하기 위한 편의용 생성자
    public DeliveryItemId(Integer deliveryId, Integer poId, Integer lineNo) {
        this.deliveryId = deliveryId;
        this.poId = poId;
        this.lineNo = lineNo;
    }

    // --- Setter 메소드 (복합키 값을 설정) ---
    public void setDeliveryId(Integer deliveryId) {
        this.deliveryId = deliveryId;
    }

    public void setPoId(Integer poId) {
        this.poId = poId;
    }

    public void setLineNo(Integer lineNo) {
        this.lineNo = lineNo;
    }

    // --- Getter 메소드 (복합키 값을 조회) ---
    public Integer getDeliveryId() {
        return deliveryId;
    }

    public Integer getPoId() {
        return poId;
    }

    public Integer getLineNo() {
        return lineNo;
    }
}