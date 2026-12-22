package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;
import java.io.Serializable;

/**
 * 납품 상세 품목(Delivery Item)을 관리하는 엔티티 클래스입니다.
 * 특정 납품 건(Delivery)에 포함된 개별 부품의 실제 입고 수량과 검수 결과(양호/불량)를 저장합니다.
 * * [특이사항]
 * 3개의 컬럼(DeliveryID, PO_ID, LineNo)을 묶어서 하나의 기본키(PK)로 사용하는
 * '복합키(Composite Key)' 패턴이 적용되어, @IdClass가 사용되었습니다.
 */
@Entity
@Data
@Table(name = "DELIVERY_ITEM")
@IdClass(DeliveryItemId.class) // 복합키 매핑을 위해 별도의 식별자 클래스 지정
public class DeliveryItem {

    // [복합키 1] 납품 번호 - 해당 물품이 어떤 운송 건에 포함되었는지 식별
    @Id
    @Column(name = "deliveryid")
    private Integer deliveryId;

    // [복합키 2] 발주 번호 - 어떤 발주서(Purchase Order)에 대한 납품인지 연결
    @Id
    @Column(name = "po_id")
    private Integer poId;

    // [복합키 3] 발주 라인 번호 - 발주서 내의 몇 번째 품목인지 구체적으로 식별
    @Id
    @Column(name = "lineno")
    private Integer lineNo;

    // 실제 입고 수량 (발주 수량과 다를 수 있음, 예: 부분 납품)
    @Column(name = "receivedqty")
    private Integer receivedQty;

    // 입고 검수 결과 (예: '양호', '파손', '불량') - 품질 관리에 활용
    @Column(name = "inspectionresult")
    private String inspectionResult;

    // --- Setter 메소드: 값 설정을 위한 메소드 ---
    public void setDeliveryId(Integer deliveryId) {
        this.deliveryId = deliveryId;
    }

    public void setPoId(Integer poId) {
        this.poId = poId;
    }

    public void setLineNo(Integer lineNo) {
        this.lineNo = lineNo;
    }

    public void setReceivedQty(Integer receivedQty) {
        this.receivedQty = receivedQty;
    }

    public void setInspectionResult(String inspectionResult) {
        this.inspectionResult = inspectionResult;
    }

    // --- Getter 메소드: 값 조회를 위한 메소드 ---
    public Integer getDeliveryId() {
        return deliveryId;
    }

    public Integer getPoId() {
        return poId;
    }

    public Integer getLineNo() {
        return lineNo;
    }

    public Integer getReceivedQty() {
        return receivedQty;
    }

    public String getInspectionResult() {
        return inspectionResult;
    }
}