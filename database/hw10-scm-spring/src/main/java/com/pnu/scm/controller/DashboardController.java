package com.pnu.scm.controller;

import com.pnu.scm.domain.ShipProject;
import com.pnu.scm.service.DashboardService;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Controller;
import org.springframework.ui.Model;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RequestParam;

import java.util.List;
import java.util.Map;

/**
 * [기능 1] 대시보드 화면 제어 컨트롤러 (Controller Layer)
 * 사용자의 웹 요청(URL)을 받아 비즈니스 로직(Service)을 실행하고,
 * 그 결과를 화면(View, HTML)에 전달하는 MVC 패턴의 진입점입니다.
 */
@Controller
@RequiredArgsConstructor
public class DashboardController {

    // 비즈니스 로직 처리를 위한 서비스 객체 주입 (Dependency Injection)
    private final DashboardService dashboardService;


    // 생성자 주입 방식 (Lombok의 @RequiredArgsConstructor와 동일한 역할)
    public DashboardController(DashboardService dashboardService) {
        this.dashboardService = dashboardService;
    }

    /**
     * 메인 페이지 리다이렉션
     * 사용자가 도메인 루트("/")로 접속했을 때, 즉시 대시보드("/dashboard")로 이동시킵니다.
     */
    @GetMapping("/")
    public String home() {
        return "redirect:/dashboard"; // 첫 화면을 대시보드로 보냄
    }

    /**
     * 대시보드 메인 화면 조회 및 검색 처리
     * @param keyword 사용자 검색어 (선박명 또는 프로젝트 ID)
     * @param model 화면(HTML)으로 데이터를 전달하는 객체
     */
    @GetMapping("/dashboard")
    public String dashboard(@RequestParam(required = false) String keyword, Model model) {

        // 1. 프로젝트 검색 로직 호출
        // 사용자가 검색어를 입력하지 않으면 전체 목록을 반환함
        List<ShipProject> projects = dashboardService.searchProjects(keyword);
        model.addAttribute("projects", projects);

        if (projects.isEmpty()) {
            model.addAttribute("message", "검색 결과가 없습니다. 정확한 ID나 선박명을 입력해주세요.");
            return "dashboard"; // 데이터 없이 뷰 반환
        }

        // 2. [UX 개선] 검색 결과가 단 1건일 경우, 자동으로 상세 분석 모드로 진입
        // 사용자가 특정 프로젝트를 찾았다고 가정하고, 즉시 비용/탄소 데이터를 계산하여 보여줌
        if (projects.size() == 1) {
            ShipProject p = projects.get(0);

            // (1) 총 발주 비용 계산 (Service 호출)
            Long totalCost = dashboardService.getTotalOrderAmount(p.getProjectId());

            // (2) 탄소 배출량(운송/보관) 집계 (Service 호출)
            Map<String, Double> carbon = dashboardService.getCarbonEmission(p.getProjectId());

            // (3) 비용 기준 Top 3 공급업체 분석
            List<Object[]> topSuppliers = dashboardService.getTop3Suppliers(p.getProjectId());
            model.addAttribute("topSuppliers", topSuppliers); // 화면으로 보냄

            // 조회된 데이터를 View로 전달
            model.addAttribute("selectedProject", p);
            model.addAttribute("totalCost", totalCost);
            model.addAttribute("carbon", carbon);

            // (4) [핵심 지표] 탄소 집약도 (Carbon Intensity) 계산
            // 매출(비용) 100만 원당 발생하는 탄소 배출량(kgCO2e)을 산출하여
            // 프로젝트의 '친환경 효율성'을 나타내는 KPI 지표로 활용함.
            double intensity = 0.0;
            if (totalCost != null && totalCost > 0) {
                // 공식: 총 탄소 배출량 / (총 비용 / 1,000,000)
                intensity = carbon.get("total") / (totalCost / 1000000.0);
            }

            // 소수점 둘째 자리까지 포맷팅하여 전달
            model.addAttribute("intensity", String.format("%.2f", intensity));
        }

        return "dashboard"; // resources/templates/dashboard.html 뷰 템플릿 반환
    }
}