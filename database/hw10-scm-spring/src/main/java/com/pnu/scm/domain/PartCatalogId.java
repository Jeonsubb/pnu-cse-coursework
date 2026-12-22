package com.pnu.scm.domain;

import lombok.Data;
import java.io.Serializable;

/**
 * PartCatalog 엔티티의 '복합키(Composite Key)'를 정의하는 식별자 클래스입니다.
 *
 * [데이터베이스 설계 관점]
 * '어떤 업체(Supplier)'가 '어떤 부품(Part)'을 공급하는지 식별하기 위해서는
 * 단일 컬럼이 아닌 두 개의 외래키(FK) 조합이 기본키(PK)가 되어야 합니다.
 * 이를 JPA에서 처리하기 위해 Serializable을 구현한 별도의 ID 클래스로 정의하였습니다.
 */
@Data
public class PartCatalogId implements Serializable {

    // 복합키 구성 요소 1: 공급업체 ID
    private Integer supplierId;

    // 복합키 구성 요소 2: 부품 ID
    private Integer partId;

    // --- 생성자 (Constructors) ---

    // [필수] JPA 프레임워크가 객체를 생성할 때 사용하는 기본 생성자
    public PartCatalogId() {}

    // [편의용] 비즈니스 로직에서 ID 객체를 쉽게 만들기 위한 생성자
    public PartCatalogId(Integer supplierId, Integer partId) {
        this.supplierId = supplierId;
        this.partId = partId;
    }

    // --- Setter 메소드 ---
    public void setSupplierId(Integer supplierId) {
        this.supplierId = supplierId;
    }

    public void setPartId(Integer partId) {
        this.partId = partId;
    }

    // --- Getter 메소드 ---
    public Integer getSupplierId() {
        return supplierId;
    }

    public Integer getPartId() {
        return partId;
    }
}