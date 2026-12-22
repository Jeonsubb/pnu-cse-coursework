package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;
import java.io.Serializable;

/**
 * 부품 카탈로그(Part Catalog) 정보를 관리하는 엔티티 클래스입니다.
 * 특정 '공급업체(Supplier)'가 특정 '부품(Part)'을 공급할 때의 조건(단가, 납기, 최소 주문량)을 정의합니다.
 *
 * [SCM 관점의 역할]
 * 동일한 부품이라도 공급업체마다 가격과 납기(Lead Time)가 다를 수 있으므로,
 * 이를 개별적으로 관리하여 최적의 발주처를 선정하는 기준 데이터로 활용됩니다.
 */
@Entity
@Data
@Table(name = "PART_CATALOG")
@IdClass(PartCatalogId.class) // 복합키(SupplierID + PartID) 설정을 위한 클래스 지정
public class PartCatalog {

    // [복합키 1] 공급업체 ID - 누가 공급하는가?
    @Id
    @Column(name = "supplierid")
    private Integer supplierId;

    // [복합키 2] 부품 ID - 무엇을 공급하는가?
    @Id
    @Column(name = "partid")
    private Integer partId;

    // 단가 (Unit Price) - 발주 금액 계산(기능 1, 2)의 기준이 됨
    @Column(name = "unitprice")
    private Integer unitPrice;

    // 리드 타임 (Lead Time) - 발주 후 입고까지 걸리는 기간 (일 단위)
    @Column(name = "leadtime")
    private Integer leadTime;

    // 최소 주문 수량 (MOQ) - 발주 시 지켜야 할 제약 조건
    @Column(name = "minorderqty")
    private Integer minOrderQty;

    // --- Setter 메소드 ---
    public void setSupplierId(Integer supplierId) {
        this.supplierId = supplierId;
    }

    public void setPartId(Integer partId) {
        this.partId = partId;
    }

    public void setUnitPrice(Integer unitPrice) {
        this.unitPrice = unitPrice;
    }

    public void setLeadTime(Integer leadTime) {
        this.leadTime = leadTime;
    }

    public void setMinOrderQty(Integer minOrderQty) {
        this.minOrderQty = minOrderQty;
    }

    // --- Getter 메소드 ---
    public Integer getSupplierId() {
        return supplierId;
    }

    public Integer getPartId() {
        return partId;
    }

    public Integer getUnitPrice() {
        return unitPrice;
    }

    public Integer getLeadTime() {
        return leadTime;
    }

    public Integer getMinOrderQty() {
        return minOrderQty;
    }
}