package com.pnu.scm.controller;

import com.pnu.scm.domain.Supplier;
import com.pnu.scm.service.SupplierService;
import org.springframework.stereotype.Controller;
import org.springframework.ui.Model;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.RequestParam;

import java.util.List;

/**
 * [기능 3] 공급업체 관리 및 리포트 컨트롤러
 * 공급업체의 통계(ESG 등급, 납품 지연율) 목록을 조회하고,
 * 특정 업체의 상세 발주 이력을 분석하는 화면을 제어합니다.
 */
@Controller
public class SupplierController {

    private final SupplierService supplierService;

    public SupplierController(SupplierService supplierService) {
        this.supplierService = supplierService;
    }

    /**
     * 공급업체 통계 목록 조회 (필터링 기능 포함)
     * @param esg       사용자가 선택한 ESG 등급 리스트 (다중 선택 가능)
     * @param maxDelay  사용자가 입력한 최대 허용 지연율 (%)
     */
    @GetMapping("/suppliers")
    public String supplierList(
            @RequestParam(required = false) List<String> esg,
            @RequestParam(required = false) Integer maxDelay,
            Model model) {

        // 1. 서비스 계층을 호출하여 필터링된 통계 데이터(DTO)를 가져옴
        model.addAttribute("list", supplierService.getSupplierStats(esg, maxDelay));

        // 2. [Sticky Input] 사용자가 선택했던 필터 조건을 화면에 유지하기 위해 다시 전달
        // 리포트 화면에서 "현재 어떤 조건으로 조회했는지" 알 수 있게 함
        model.addAttribute("selectedEsg", esg);
        model.addAttribute("selectedDelay", maxDelay);

        return "supplier_list"; // supplier_list.html 뷰 반환
    }

    /**
     * 공급업체 상세 분석 (Detail View)
     * 특정 업체의 기본 정보와 최근 거래 내역(발주+납품 상태)을 조회합니다.
     * @param id 조회할 공급업체 ID (Path Variable)
     */
    @GetMapping("/suppliers/{id}")
    public String supplierDetail(@PathVariable Integer id, Model model) {
        // 1. 업체 기본 정보 조회
        Supplier supplier = supplierService.getSupplier(id);

        // 2. [데이터 조인] 최근 발주 내역과 납품 상태(Status)를 함께 조회
        // Service에서 PurchaseOrder와 Delivery를 조인하여 Object[] 형태로 반환한 데이터를 그대로 뷰로 전달
        List<Object[]> recentOrders = supplierService.getRecentOrdersWithStatus(id);

        model.addAttribute("supplier", supplier);
        model.addAttribute("orders", recentOrders); // 화면에서 인덱스([0]:PO, [1]:Status)로 접근

        return "supplier_detail"; // supplier_detail.html 뷰 반환
    }
}