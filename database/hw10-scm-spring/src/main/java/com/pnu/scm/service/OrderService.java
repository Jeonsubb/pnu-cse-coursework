package com.pnu.scm.service;

import com.pnu.scm.domain.*;
import jakarta.persistence.EntityManager;
import jakarta.persistence.PersistenceContext;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Isolation;
import org.springframework.transaction.annotation.Transactional;

import java.time.LocalDate;

/**
 * [기능 2] 발주 및 트랜잭션 관리 서비스
 * 신규 발주 생성부터 재고 반영까지의 일련의 과정을 하나의 트랜잭션으로 처리합니다.
 * ACID 원칙을 준수하며, 동시성 이슈 제어를 위한 격리 수준 설정이 적용되어 있습니다.
 */
@Service
public class OrderService {

    // [로깅] 시스템 운영 기록을 위한 Logger 객체 (Slf4j)
    private static final Logger log = LoggerFactory.getLogger(OrderService.class);

    @PersistenceContext
    private EntityManager em;

    /**
     * 신규 발주 생성 프로세스 (Atomic Operation)
     * 1. 발주서(Header) 및 상세(Line) 생성
     * 2. 납품(Delivery) 자동 생성
     * 3. 재고(Inventory) 자동 증가 (Upsert)
     *
     * [기술적 구현 사항]
     * @Transactional: 중간에 오류 발생 시 모든 작업을 취소(Rollback)하여 데이터 정합성 보장.
     * isolation = Isolation.READ_COMMITTED: Dirty Read 방지 (커밋된 데이터만 읽기 허용).
     */
    @Transactional(rollbackFor = Exception.class, isolation = Isolation.READ_COMMITTED)
    public void createOrder(Integer projectId, Integer supplierId,
                            Integer partId, Integer quantity, Integer price,
                            Integer warehouseId) throws Exception {

        // [Log] 트랜잭션 시작 기록 (Transaction Start)
        log.info("🔄 [Transaction Start] Initiating new order process (ProjectID: {}, PartID: {})", projectId, partId);

        try {
            // 1. 참조 무결성 확인 (Validate Existence)
            // 발주를 넣기 전, 관련된 프로젝트, 공급업체, 부품, 창고가 실제로 존재하는지 검증
            ShipProject project = em.find(ShipProject.class, projectId);
            Supplier supplier = em.find(Supplier.class, supplierId);
            Part part = em.find(Part.class, partId);
            Warehouse warehouse = em.find(Warehouse.class, warehouseId);

            if (project == null || supplier == null || part == null || warehouse == null) {
                throw new Exception("Invalid ID: One of the referenced entities does not exist.");
            }

            // 2. 발주서 헤더 생성 (Create Purchase Order Header)
            PurchaseOrder po = new PurchaseOrder();
            po.setOrderDate(LocalDate.now());
            po.setStatus("발주완료");
            po.setEngineerName("Jeon Dong-hoon"); // 실명제 (책임 소재 명확화)
            po.setProjectId(projectId);
            po.setSupplierId(supplierId);
            em.persist(po); // DB 저장 (Insert)

            // 3. 발주 상세 항목 생성 (Create PO Line)
            POLine line = new POLine();
            line.setPoId(po.getPoId()); // 위에서 생성된 PO의 ID를 할당
            line.setLineNo(1);
            line.setPartId(partId);
            line.setQuantity(quantity);
            line.setOrderedPrice(price);
            line.setDueDate(LocalDate.now().plusDays(14)); // 납기는 2주 후로 자동 설정
            em.persist(line);

            // 4. 초기 납품 데이터 자동 생성 (Auto-Create Delivery)
            // 스마트 SCM 시나리오: 발주와 동시에 물류 트래킹이 시작됨을 가정
            Delivery delivery = new Delivery();
            delivery.setArrivalDate(LocalDate.now());
            delivery.setTransportMode("Truck");
            delivery.setDistance(50.0);
            delivery.setStatus("정상");
            delivery.setPoId(po.getPoId());
            em.persist(delivery);

            // 5. 납품 검수 결과 기록 (Inspection)
            // 초기 입고량은 발주량의 50%로 가정 (Partial Delivery 시나리오)
            int receivedQty = quantity / 2;

            DeliveryItem item = new DeliveryItem();
            item.setDeliveryId(delivery.getDeliveryId());
            item.setPoId(po.getPoId());
            item.setLineNo(1);
            item.setReceivedQty(receivedQty);
            item.setInspectionResult("양호 - 초기 자동 입고");
            em.persist(item);

            // 6. 재고 반영 (Inventory Upsert Logic)
            // 가장 중요한 로직: 기존 재고가 있으면 Update, 없으면 Insert
            InventoryId invId = new InventoryId(partId, warehouseId); // 복합키 객체 생성
            Inventory inventory = em.find(Inventory.class, invId);

            if (inventory == null) {
                // [CASE 1] 신규 재고 등록 (INSERT)
                inventory = new Inventory();
                inventory.setPartId(partId);
                inventory.setWarehouseId(warehouseId);
                inventory.setQuantity(receivedQty);
                em.persist(inventory);
            } else {
                // [CASE 2] 기존 재고 증가 (UPDATE)
                // JPA의 Dirty Checking 기능에 의해, 값만 변경하면 트랜잭션 커밋 시 자동 Update 쿼리 발생
                inventory.setQuantity(inventory.getQuantity() + receivedQty);
            }

            // [Log] 트랜잭션 정상 수행 완료 (Commit Success)
            log.info("!!!!!! [Transaction Commit] PO(ID:{}) created and Inventory(Qty:{}) updated successfully", po.getPoId(), receivedQty);

        } catch (Exception e) {
            // [Log] 오류 발생 시 롤백 기록 (Rollback triggered)
            log.error("!!!!!! [Transaction Rollback] Process failed, rolling back all changes: {}", e.getMessage());

            // 중요: 예외를 다시 던져야 Spring이 트랜잭션을 롤백할 수 있음
            throw e;
        }
    }
}