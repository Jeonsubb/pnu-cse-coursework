package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;
import java.io.Serializable;
import java.time.LocalDate;

/**
 * 발주서의 상세 품목(Purchase Order Line)을 관리하는 엔티티 클래스입니다.
 * 하나의 발주서(Header)에 포함된 구체적인 부품, 수량, 금액, 납기일 정보를 저장합니다.
 *
 * [Master-Detail 구조]
 * PurchaseOrder(헤더)와 1:N 관계를 가지며, 실제 발주 금액 산출(수량 x 단가)의 기준이 되는 테이블입니다.
 */
@Entity
@Data
@Table(name = "PO_LINE")
@IdClass(POLine.class) // 주의: 별도의 ID 클래스(POLineId)가 있다면 수정 필요
public class POLine {

    // [복합키 1] 발주 번호 - 어떤 발주서에 속하는지 식별
    @Id
    @Column(name = "po_id")
    private Integer poId;

    // [복합키 2] 라인 번호 - 해당 발주서 내에서의 순번 (1, 2, 3...)
    @Id
    @Column(name = "lineno")
    private Integer lineNo;

    // 발주 대상 부품 ID
    @Column(name = "partid")
    private Integer partId;

    // 발주 수량
    private Integer quantity;

    // 발주 단가 (Ordered Price) - PartCatalog의 기준 단가와 다를 수 있음(할인 등)
    @Column(name = "orderedprice")
    private Integer orderedPrice;

    // 납기 예정일 (Due Date) - 해당 품목이 언제까지 입고되어야 하는지 지정
    @Column(name = "duedate")
    private LocalDate dueDate;

    // --- Setter 메소드 ---
    public void setPoId(Integer poId) {
        this.poId = poId;
    }

    public void setLineNo(Integer lineNo) {
        this.lineNo = lineNo;
    }

    public void setPartId(Integer partId) {
        this.partId = partId;
    }

    public void setQuantity(Integer quantity) {
        this.quantity = quantity;
    }

    public void setOrderedPrice(Integer orderedPrice) {
        this.orderedPrice = orderedPrice;
    }

    public void setDueDate(LocalDate dueDate) {
        this.dueDate = dueDate;
    }

    // --- Getter 메소드 ---
    public Integer getPoId() {
        return poId;
    }

    public Integer getLineNo() {
        return lineNo;
    }

    public Integer getPartId() {
        return partId;
    }

    public Integer getQuantity() {
        return quantity;
    }

    public Integer getOrderedPrice() {
        return orderedPrice;
    }

    public LocalDate getDueDate() {
        return dueDate;
    }
}