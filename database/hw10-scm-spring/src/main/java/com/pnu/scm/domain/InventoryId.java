package com.pnu.scm.domain;

import lombok.Data;
import java.io.Serializable;

/**
 * Inventory 엔티티의 '복합키(Composite Key)'를 정의하는 식별자 클래스입니다.
 * * [기술적 구현 사항 - 보고서 참고용]
 * 1. JPA 표준 명세에 따라 복합키 클래스는 반드시 Serializable 인터페이스를 구현해야 합니다.
 * (객체를 직렬화하여 세션 간에 ID를 전달하거나 캐싱하기 위함)
 * 2. Inventory 엔티티 내의 @Id 필드명(partId, warehouseId)과 정확히 일치해야 매핑됩니다.
 * 3. JPA 프레임워크가 리플렉션을 통해 객체를 생성할 수 있도록 기본 생성자가 필수입니다.
 */
@Data
public class InventoryId implements Serializable {

    // 복합키 구성 요소 1: 부품 식별자
    private Integer partId;

    // 복합키 구성 요소 2: 창고 식별자
    private Integer warehouseId;

    // --- 생성자 (Constructors) ---

    // [필수] JPA 스펙상 반드시 필요한 기본 생성자 (No-args Constructor)
    public InventoryId() {}

    // [편의용] 서비스 계층에서 ID 객체를 쉽게 생성하기 위해 추가한 생성자
    // 예: em.find(Inventory.class, new InventoryId(101, 5));
    public InventoryId(Integer partId, Integer warehouseId) {
        this.partId = partId;
        this.warehouseId = warehouseId;
    }

    // --- Getter/Setter 메소드 ---

    public Integer getPartId() {
        return partId;
    }

    public void setPartId(Integer partId) {
        this.partId = partId;
    }

    public void setWarehouseId(Integer warehouseId) {
        this.warehouseId = warehouseId;
    }

    public Integer getWarehouseId() {
        return warehouseId;
    }
}