package com.pnu.scm.service;

import com.pnu.scm.domain.*;
import jakarta.persistence.EntityManager;
import jakarta.persistence.PersistenceContext;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.List;
import java.util.Map;
import java.util.HashMap;

/**
 * [기능 1] 대시보드 및 리포트 서비스
 * 선박 건조 프로젝트의 비용, 공정, 환경(탄소) 데이터를 집계하여 제공하는 비즈니스 로직을 담당합니다.
 * 복잡한 통계 처리를 위해 단순 CRUD가 아닌 JPQL의 집계 함수(SUM, COUNT)와 JOIN을 적극 활용했습니다.
 */
@Service
@RequiredArgsConstructor
@Transactional(readOnly = true) // 조회 전용 트랜잭션 (성능 최적화)
public class DashboardService {

    // JPQL을 직접 작성하여 정밀한 쿼리 제어를 하기 위해 EntityManager 주입
    @PersistenceContext
    private EntityManager em;

    /**
     * 1. 프로젝트 검색 기능
     * 사용자가 입력한 키워드가 숫자면 'ID 검색', 문자면 '선박명 검색(LIKE)'으로 자동 분기하여 처리합니다.
     */
    public List<ShipProject> searchProjects(String keyword) {
        if (keyword == null || keyword.isEmpty()) {
            // 키워드가 없으면 전체 프로젝트 목록 반환
            return em.createQuery("select p from ShipProject p", ShipProject.class)
                    .getResultList();
        }

        // 입력값이 숫자인지 확인하여 ID 검색 시도
        try {
            int pid = Integer.parseInt(keyword);
            return em.createQuery("select p from ShipProject p where p.projectId = :pid", ShipProject.class)
                    .setParameter("pid", pid)
                    .getResultList();
        } catch (NumberFormatException e) {
            // 숫자가 아니면 선박명(ShipName)에 대한 부분 일치 검색 수행
            return em.createQuery("select p from ShipProject p where p.shipName like :name", ShipProject.class)
                    .setParameter("name", "%" + keyword + "%")
                    .getResultList();
        }
    }

    /**
     * 2. 총 발주 금액(Total Order Amount) 계산
     * 해당 프로젝트에 속한 모든 발주 건의 (단가 * 수량)을 합산합니다.
     * [구현 특징] Java 반복문 대신 DB 차원의 SUM() 함수를 사용하여 성능을 최적화했습니다.
     */
    public Long getTotalOrderAmount(Integer projectId) {
        try {
            return em.createQuery(
                            "select sum(pl.orderedPrice * pl.quantity) from POLine pl " +
                                    "join PurchaseOrder po on pl.poId = po.poId " +
                                    "where po.projectId = :projectId", Long.class)
                    .setParameter("projectId", projectId)
                    .getSingleResult();
        } catch (Exception e) {
            return 0L; // 데이터가 없을 경우 0 반환
        }
    }

    /**
     * [요구사항 핵심] 비용 기준 Top 3 공급업체 조회
     * 가장 많은 비용을 지출한 상위 3개 업체를 추출합니다.
     * [구현 특징] GROUP BY와 ORDER BY DESC를 사용하고, setMaxResults(3)으로 결과 개수를 제한했습니다.
     */
    public List<Object[]> getTop3Suppliers(Integer projectId) {
        String jpql = "SELECT s.name, SUM(pl.orderedPrice * pl.quantity) " +
                "FROM POLine pl " +
                "JOIN PurchaseOrder po ON pl.poId = po.poId " +
                "JOIN Supplier s ON po.supplierId = s.supplierId " +
                "WHERE po.projectId = :pid " +
                "GROUP BY s.name " +
                "ORDER BY SUM(pl.orderedPrice * pl.quantity) DESC";

        return em.createQuery(jpql, Object[].class)
                .setParameter("pid", projectId)
                .setMaxResults(3) // 상위 3개만 제한 (Limit)
                .getResultList();
    }


    /**
     * 3. 프로젝트별 탄소 배출량 집계 (Carbon Emission Report)
     * 프로젝트와 관련된 모든 탄소 기록을 '운송'과 '보관' 유형별로 나누어 합산합니다.
     *
     * [복잡한 관계 처리]
     * - 보관 탄소: ProjectID와 직접 연결되므로 단순 조회.
     * - 운송 탄소: Project -> PO -> Delivery -> CarbonRecord 순으로 연결되므로,
     * 서브쿼리 또는 다단계 조회를 통해 해당 프로젝트의 모든 운송 건을 찾아 합산합니다.
     */
    public Map<String, Double> getCarbonEmission(Integer projectId) {
        Map<String, Double> result = new HashMap<>();

        // (1) 운송 탄소 계산 로직
        // 단계 1: 현재 프로젝트(projectId)에 속한 모든 Delivery ID를 먼저 추출
        List<Integer> deliveryIds = em.createQuery(
                        "select d.deliveryId from Delivery d " +
                                "join PurchaseOrder po on d.poId = po.poId " +
                                "where po.projectId = :pid", Integer.class)
                .setParameter("pid", projectId)
                .getResultList();

        Double transportCarbon = 0.0;
        if (!deliveryIds.isEmpty()) {
            // 단계 2: 추출한 Delivery ID들에 해당하는 탄소 기록(Type='운송')만 합산 (IN 절 사용)
            try {
                transportCarbon = em.createQuery(
                                "select sum(c.amountCo2e) from CarbonRecord c " +
                                        "where c.type = '운송' and c.refId in :ids", Double.class)
                        .setParameter("ids", deliveryIds)
                        .getSingleResult();
            } catch (Exception e) { transportCarbon = 0.0; }
        }

        // (2) 보관/공정 탄소 계산 로직
        // CarbonRecord가 ProjectID를 직접 참조(Ref_ID)하고 있으므로 바로 조회 가능
        Double storageCarbon = 0.0;
        try {
            storageCarbon = em.createQuery(
                            "select sum(c.amountCo2e) from CarbonRecord c " +
                                    "where c.type = '보관' and c.refId = :pid", Double.class)
                    .setParameter("pid", projectId)
                    .getSingleResult();
        } catch (Exception e) { storageCarbon = 0.0; }

        // Null Safety 처리 (값이 없으면 0.0)
        if (transportCarbon == null) transportCarbon = 0.0;
        if (storageCarbon == null) storageCarbon = 0.0;

        // 결과 맵핑 (운송, 보관, 총합)
        result.put("transport", transportCarbon);
        result.put("storage", storageCarbon);
        result.put("total", transportCarbon + storageCarbon);

        return result;
    }
}