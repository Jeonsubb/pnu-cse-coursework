package com.pnu.scm.domain;

import jakarta.persistence.*;
import lombok.Data;

/**
 * 부품을 납품하는 공급업체(Supplier) 정보를 관리하는 엔티티 클래스입니다.
 * 공급망의 시작점(Source)으로서, 업체의 기본 정보뿐만 아니라 'ESG 등급'을 포함하고 있습니다.
 *
 * [기능 3 구현 핵심]
 * 이 클래스의 'esgGrade' 필드는 공급업체 리포트 기능에서
 * 친환경 업체를 선별(Filtering)하고 평가하는 핵심 지표로 활용됩니다.
 */
@Entity
@Data
@Table(name = "SUPPLIER")
public class Supplier {

    // 기본키(PK): 공급업체 ID (자동 생성)
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    @Column(name = "supplierid")
    private Integer supplierId;

    // 업체명 (예: SteelCo, EngineTech)
    private String name;

    // 국가 (예: Korea, Germany) - 물류 시작점의 위치 정보
    private String country;

    // 담당자명 - 소통 채널 관리
    @Column(name = "managername")
    private String managerName;

    // 연락처 (이메일/전화번호)
    @Column(name = "contactinfo")
    private String contactInfo;

    // [핵심 필드] ESG 등급 (A ~ D)
    // Environment(환경), Social(사회), Governance(지배구조) 평가 등급
    // 지속가능한 SCM 구축을 위해 발주처 선정 시 중요 고려 사항이 됨
    @Column(name = "esg_grade")
    private String esgGrade;

    // --- Setter 메소드 ---
    public void setSupplierId(Integer supplierId) {
        this.supplierId = supplierId;
    }

    public void setName(String name) {
        this.name = name;
    }

    public void setCountry(String country) {
        this.country = country;
    }

    public void setManagerName(String managerName) {
        this.managerName = managerName;
    }

    public void setContactInfo(String contactInfo) {
        this.contactInfo = contactInfo;
    }

    public void setEsgGrade(String esgGrade) {
        this.esgGrade = esgGrade;
    }

    // --- Getter 메소드 ---
    public Integer getSupplierId() {
        return supplierId;
    }

    public String getName() {
        return name;
    }

    public String getCountry() {
        return country;
    }

    public String getManagerName() {
        return managerName;
    }

    public String getContactInfo() {
        return contactInfo;
    }

    public String getEsgGrade() {
        return esgGrade;
    }
}