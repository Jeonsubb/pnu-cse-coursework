# 정보보안 (2025-1)

## des-modes
DES 블록 암호(IP, 16라운드 Feistel, S-box, 키 스케줄)를 직접 구현하고 그 위에 4가지 운용 모드를 붙였습니다.

- CBC, CFB, OFB, CTR 암호화·복호화
- PKCS#7 방식 패딩 추가와 복호화 후 패딩 검증
- `des_modes.cpp` 상단 `BLOCK_MODE` 값(1~4)으로 모드 선택

Visual Studio(MSVC) 기준 코드라 `scanf_s`를 씁니다. 다른 컴파일러에서는 `scanf`로 바꿔야 합니다.

## reports
- `des_modes.pdf`: DES 운용 모드 구현 보고서 (전체 소스 포함)
- `classic_ciphers.pdf`: 고전 암호(Affine, Vigenere, Rail Fence, 치환 암호 등) 직접 구현 실습
- `malicious_software.pdf`: 악성코드 유형과 대응 정리
