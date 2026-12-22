package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;
import java.io.Serializable;

/**
 * 창고별 부품 재고(Inventory) 현황을 관리하는 엔티티 클래스입니다.
 * '어떤 창고(Warehouse)'에 '어떤 부품(Part)'이 '몇 개(Quantity)' 있는지를 저장합니다.
 *
 * [구현 특징]
 * 하나의 재고 기록을 식별하기 위해서는 '부품 ID'와 '창고 ID'가 모두 필요하므로,
 * 두 개의 컬럼을 묶어 기본키(PK)로 사용하는 '복합키(Composite Key)' 전략(@IdClass)을 적용했습니다.
 */
@Entity
@Data
@Table(name = "INVENTORY")
@IdClass(InventoryId.class) // 복합키 매핑을 위한 식별자 클래스 지정
public class Inventory {

    // [복합키 1] 부품 ID - 재고의 대상이 되는 부품 식별
    @Id
    @Column(name = "partid")
    private Integer partId;

    // [복합키 2] 창고 ID - 부품이 보관된 장소 식별
    @Id
    @Column(name = "warehouseid")
    private Integer warehouseId;

    // 현재 보관 중인 재고 수량 (발주/납품 시 증가, 출고 시 감소)
    private Integer quantity;

    // --- Setter 메소드: 외부에서 값을 설정할 때 사용 ---
    public void setPartId(Integer partId) {
        this.partId = partId;
    }

    public void setWarehouseId(Integer warehouseId) {
        this.warehouseId = warehouseId;
    }

    public void setQuantity(Integer quantity) {
        this.quantity = quantity;
    }

    // --- Getter 메소드: 외부에서 값을 조회할 때 사용 ---
    public Integer getPartId() {
        return partId;
    }

    public Integer getWarehouseId() {
        return warehouseId;
    }

    public Integer getQuantity() {
        return quantity;
    }
}