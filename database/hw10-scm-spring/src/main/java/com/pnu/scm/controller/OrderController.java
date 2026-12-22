package com.pnu.scm.controller;

import com.pnu.scm.service.OrderService;
import org.springframework.stereotype.Controller;
import org.springframework.ui.Model;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestParam;

/**
 * [기능 2] 발주 관리 컨트롤러 (Controller Layer)
 * 신규 발주 등록 화면을 제공하고, 사용자의 입력 값을 받아 발주 트랜잭션을 실행합니다.
 * 성공 시 결과 페이지로 이동하고, 실패 시 에러 메시지와 함께 폼으로 복귀합니다.
 */
@Controller
public class OrderController {

    private final OrderService orderService;

    // 생성자 주입 (Constructor Injection)
    public OrderController(OrderService orderService) {
        this.orderService = orderService;
    }

    /**
     * 발주 등록 폼 화면 이동
     * 사용자가 발주 정보를 입력할 수 있는 HTML 페이지(order_form.html)를 반환합니다.
     */
    @GetMapping("/order")
    public String orderForm() {
        return "order_form";
    }

    /**
     * 발주 요청 처리 (Process Order)
     * 사용자가 폼에 입력한 데이터를 받아 실질적인 트랜잭션 서비스(createOrder)를 호출합니다.
     *
     * @param projectId   프로젝트 ID
     * @param supplierId  공급업체 ID
     * @param partId      부품 ID
     * @param quantity    발주 수량
     * @param price       발주 단가
     * @param warehouseId 입고될 창고 ID
     */
    @PostMapping("/order")
    public String processOrder(
            @RequestParam Integer projectId,
            @RequestParam Integer supplierId,
            @RequestParam Integer partId,
            @RequestParam Integer quantity,
            @RequestParam Integer price,
            @RequestParam Integer warehouseId,
            Model model) {

        try {
            // [핵심 로직] 트랜잭션 서비스 호출 (Transaction Call)
            // 발주서 생성 -> 상세 등록 -> 납품 생성 -> 재고 반영이 하나의 작업으로 실행됨
            orderService.createOrder(projectId, supplierId, partId, quantity, price, warehouseId);

            // [성공 처리] 예외 없이 실행되면 성공 메시지를 담아 완료 화면으로 이동
            model.addAttribute("message", "발주 등록 완료 (납품 50% 및 재고 반영 성공)");
            return "order_success";

        } catch (Exception e) {
            // [실패 처리] 트랜잭션 롤백(Rollback) 발생 시 처리
            // 서비스 계층에서 던진 예외를 잡아, 사용자에게 실패 원인을 알림
            e.printStackTrace(); // 서버 로그에 에러 기록
            model.addAttribute("error", "발주 등록 실패: " + e.getMessage());
            return "order_form"; // 입력 폼으로 되돌아가서 재입력 유도
        }
    }
}