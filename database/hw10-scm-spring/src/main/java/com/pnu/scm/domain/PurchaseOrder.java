package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;
import java.time.LocalDate;

/**
 * 발주서(Purchase Order)의 헤더(Header) 정보를 관리하는 엔티티 클래스입니다.
 * 언제(Date), 누가(Engineer), 어떤 프로젝트(Project)를 위해, 누구에게(Supplier) 발주했는지 저장합니다.
 *
 * [SCM 시스템에서의 역할]
 * 시스템의 가장 핵심적인 트랜잭션 데이터로, '프로젝트(수요)'와 '공급업체(공급)'를 연결하는 매개체 역할을 합니다.
 * 상세 품목은 1:N 관계인 PO_LINE 테이블에서 관리되는 Master-Detail 구조를 가집니다.
 */
@Entity
@Data
@Table(name = "PURCHASE_ORDER")
public class PurchaseOrder {

    // 기본키(PK): 발주 번호 (Auto Increment)
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    @Column(name = "po_id")
    private Integer poId;

    // 발주 일자 - 리포트 집계(월별/년별 발주액)의 기준이 됨
    @Column(name = "orderdate")
    private LocalDate orderDate;

    // 발주 상태 (예: '요청', '발주완료', '취소') - 트랜잭션의 진행 단계를 관리
    private String status;

    // 담당 엔지니어명 - 실명제 운영을 통한 책임 소재 명확화
    @Column(name = "engineername")
    private String engineerName;

    // [외래키 1] 프로젝트 ID - 이 자재가 어떤 선박 건조 프로젝트에 필요한지 식별
    @Column(name = "projectid")
    private Integer projectId;

    // [외래키 2] 공급업체 ID - 어떤 업체에게 발주를 냈는지 식별
    @Column(name = "supplierid")
    private Integer supplierId;

    // --- Setter 메소드 ---
    public void setPoId(Integer poId) {
        this.poId = poId;
    }

    public void setOrderDate(LocalDate orderDate) {
        this.orderDate = orderDate;
    }

    public void setStatus(String status) {
        this.status = status;
    }

    public void setEngineerName(String engineerName) {
        this.engineerName = engineerName;
    }

    public void setProjectId(Integer projectId) {
        this.projectId = projectId;
    }

    public void setSupplierId(Integer supplierId) {
        this.supplierId = supplierId;
    }

    // --- Getter 메소드 ---
    public Integer getPoId() {
        return poId;
    }

    public LocalDate getOrderDate() {
        return orderDate;
    }

    public String getStatus() {
        return status;
    }

    public String getEngineerName() {
        return engineerName;
    }

    public Integer getProjectId() {
        return projectId;
    }

    public Integer getSupplierId() {
        return supplierId;
    }
}