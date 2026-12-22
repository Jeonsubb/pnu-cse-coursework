package com.pnu.scm.domain;

import lombok.Data;
import java.io.Serializable;

/**
 * POLine 엔티티의 '복합키(Composite Key)'를 정의하는 식별자 클래스입니다.
 *
 * [식별자 설계 의도]
 * 하나의 발주서(poId) 안에는 여러 개의 품목(lineNo 1, 2, 3...)이 존재합니다.
 * 따라서 '발주 번호' 하나만으로는 특정 품목을 유일하게 식별할 수 없으며,
 * '발주 번호'와 '라인 번호'가 결합되어야만 유일한 기본키(PK)가 됩니다.
 * 이를 기술적으로 구현하기 위해 Serializable을 구현한 별도의 ID 클래스를 작성했습니다.
 */
@Data
public class POLineId implements Serializable {

    // 복합키 구성 요소 1: 발주 번호 (Purchase Order ID)
    private Integer poId;

    // 복합키 구성 요소 2: 라인 번호 (Line Number) - 1, 2, 3...
    private Integer lineNo;

    // --- 생성자 (Constructors) ---

    // [필수] JPA 프레임워크 사용을 위한 기본 생성자
    public POLineId() {}

    // [편의용] ID 객체를 손쉽게 생성하기 위한 생성자
    public POLineId(Integer poId, Integer lineNo) {
        this.poId = poId;
        this.lineNo = lineNo;
    }

    // --- Setter 메소드 ---
    public void setPoId(Integer poId) {
        this.poId = poId;
    }

    public void setLineNo(Integer lineNo) {
        this.lineNo = lineNo;
    }

    // --- Getter 메소드 ---
    public Integer getPoId() {
        return poId;
    }

    public Integer getLineNo() {
        return lineNo;
    }
}