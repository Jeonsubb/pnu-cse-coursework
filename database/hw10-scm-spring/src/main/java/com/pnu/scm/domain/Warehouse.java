package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;

/**
 * 자재와 부품을 보관하는 창고(Warehouse) 정보를 관리하는 엔티티 클래스입니다.
 * 공급망의 물류 거점(Node)으로서 재고 관리(Inventory)의 물리적 기준이 됩니다.
 *
 * [스마트 SCM 특징]
 * 단순 위치 정보뿐만 아니라 '온도 조절(TempControl)' 여부를 관리하여,
 * 특수 자재의 보관 가능 여부 및 보관 시 발생하는 에너지 소모(탄소 배출) 차이를 반영할 수 있도록 설계했습니다.
 */
@Entity
@Data
@Table(name = "WAREHOUSE")
public class Warehouse {

    // 기본키(PK): 창고 ID (자동 생성)
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    @Column(name = "warehouseid")
    private Integer warehouseId;

    // 창고 명칭 (예: 제1 자재창고, 위험물 창고)
    private String name;

    // 창고 위치 (예: Zone A, Busan Port) - 물류 동선 파악 시 활용
    private String location;

    // [특이사항] 온도 조절 설비 보유 여부 (Boolean)
    // True일 경우 냉장/냉동이 필요한 정밀 부품 보관이 가능함을 의미하며,
    // 일반 창고 대비 보관 단계의 탄소 배출량이 다르게 산정될 수 있음.
    @Column(name = "istempcontrol")
    private Boolean isTempControl;

    // --- Setter 메소드 ---
    public void setWarehouseId(Integer warehouseId) {
        this.warehouseId = warehouseId;
    }

    public void setName(String name) {
        this.name = name;
    }

    public void setLocation(String location) {
        this.location = location;
    }

    public void setTempControl(Boolean tempControl) {
        isTempControl = tempControl;
    }

    // --- Getter 메소드 ---
    public Integer getWarehouseId() {
        return warehouseId;
    }

    public String getName() {
        return name;
    }

    public String getLocation() {
        return location;
    }

    public Boolean getTempControl() {
        return isTempControl;
    }
}