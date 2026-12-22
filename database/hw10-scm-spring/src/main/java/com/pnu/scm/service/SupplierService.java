package com.pnu.scm.service;

import com.pnu.scm.domain.*;
import jakarta.persistence.EntityManager;
import jakarta.persistence.PersistenceContext;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.ArrayList;
import java.util.List;
import java.util.stream.Collectors;

/**
 * [기능 3] 공급업체 관리 및 분석 서비스
 * 공급업체(Supplier)별로 발주 이력을 분석하여 '총 거래 금액'과 '납품 지연율'을 산출합니다.
 * 또한, 사용자가 설정한 조건(ESG 등급, 최대 지연율)에 따라 업체를 필터링하는 기능을 제공합니다.
 */
@Service
@Transactional(readOnly = true) // 데이터 조회 위주의 로직이므로 읽기 전용 트랜잭션 적용
public class SupplierService {

    @PersistenceContext
    private EntityManager em;

    /**
     * 1. 공급업체 통계 지표 산출 및 리포트 생성
     * [구현 로직]
     * (1) 모든 공급업체 목록 조회
     * (2) 각 업체별로 발주 금액 합계와 지연 배송 건수를 쿼리로 조회
     * (3) 지연율을 계산하여 DTO에 매핑
     * (4) Java Stream API를 사용하여 메모리 내에서 사용자 조건 필터링 수행
     */
    public List<SupplierStatDto> getSupplierStats(List<String> esgFilter, Integer maxDelayRate) {

        // 모든 공급업체 기본 정보 조회
        List<Supplier> suppliers = em.createQuery("select s from Supplier s", Supplier.class).getResultList();
        List<SupplierStatDto> result = new ArrayList<>();

        for (Supplier s : suppliers) {
            // [통계 1] 총 발주 금액 (Total Order Amount)
            // 해당 업체의 모든 발주 상세(PO_LINE) 금액 합산
            Long totalAmount = em.createQuery(
                            "select sum(pl.orderedPrice * pl.quantity) from POLine pl " +
                                    "join PurchaseOrder po on pl.poId = po.poId " +
                                    "where po.supplierId = :sid", Long.class)
                    .setParameter("sid", s.getSupplierId())
                    .getSingleResult();

            // [통계 2] 납품 지연율 (Delay Rate) 계산
            // 2-1. 전체 납품 건수 조회
            Long totalDelivery = em.createQuery(
                            "select count(d) from Delivery d " +
                                    "join PurchaseOrder po on d.poId = po.poId " +
                                    "where po.supplierId = :sid", Long.class)
                    .setParameter("sid", s.getSupplierId())
                    .getSingleResult();

            // 2-2. 지연된 납품 건수 조회 (Status가 '지연'인 경우)
            Long delayDelivery = em.createQuery(
                            "select count(d) from Delivery d " +
                                    "join PurchaseOrder po on d.poId = po.poId " +
                                    "where po.supplierId = :sid and d.status = '지연'", Long.class)
                    .setParameter("sid", s.getSupplierId())
                    .getSingleResult();

            // 2-3. 백분율 환산 (0으로 나누기 방지 로직 포함)
            double rate = 0.0;
            if (totalDelivery > 0) {
                rate = (double) delayDelivery / totalDelivery * 100.0;
            }

            // Entity 정보와 계산된 통계 값을 DTO에 담아 리스트에 추가
            result.add(new SupplierStatDto(s, totalAmount, rate));
        }

        // [핵심 기능] Stream API를 활용한 동적 필터링 (Dynamic Filtering)
        // 사용자가 선택한 ESG 등급과 지연율 상한선 조건에 맞는 업체만 추출
        return result.stream()
                .filter(dto -> {
                    // ESG 필터: 선택된 값이 없으면 전체 조회, 있으면 해당 등급 포함 여부 확인
                    boolean esgMatch = (esgFilter == null || esgFilter.isEmpty()) || esgFilter.contains(dto.getEsgGrade());
                    // 지연율 필터: 설정된 최대 지연율보다 작거나 같은지 확인
                    boolean rateMatch = (maxDelayRate == null) || (dto.getDelayRate() <= maxDelayRate);

                    return esgMatch && rateMatch;
                })
                .collect(Collectors.toList());
    }

    /**
     * [상세 보기] 특정 업체의 최근 발주 및 납품 현황 조회
     * [구현 특징]
     * - PurchaseOrder(발주)와 Delivery(납품) 정보를 한 번에 보기 위해 LEFT JOIN을 사용했습니다.
     * - 최근 데이터 파악을 용이하게 하기 위해 날짜 내림차순 정렬 및 상위 5개만 조회합니다.
     */
    public List<Object[]> getRecentOrdersWithStatus(Integer supplierId) {
        String jpql = "SELECT po, d.status " +
                "FROM PurchaseOrder po " +
                "LEFT JOIN Delivery d ON po.poId = d.poId " + // 아직 납품되지 않은 발주도 조회하기 위해 LEFT JOIN 사용
                "WHERE po.supplierId = :sid " +
                "ORDER BY po.orderDate DESC";

        return em.createQuery(jpql, Object[].class)
                .setParameter("sid", supplierId)
                .setMaxResults(5) // 최근 5건만 조회 (Pagination 효과)
                .getResultList();
    }

    // 단순 업체 정보 단건 조회
    public Supplier getSupplier(Integer supplierId) {
        return em.find(Supplier.class, supplierId);
    }
}