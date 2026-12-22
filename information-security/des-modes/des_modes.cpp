#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DES.h"

#define BLOCK_MODE 4	/* 1: CBC, 2: CFB, 3: OFB, 4: CTR */

void apply_padding(BYTE* buffer, int real_len, int pad_len) {
	for (int i = 0; i < pad_len; i++)
		buffer[real_len + i] = (BYTE)pad_len;
}

int remove_padding(BYTE* buffer, int msg_len) {
	int pad_len = buffer[msg_len - 1];
	if (pad_len <= 0 || pad_len > BLOCK_SIZE) return msg_len;

	// 실제 패딩 값이 모두 같은지 검증
	for (int i = 0; i < pad_len; i++) {
		if (buffer[msg_len - 1 - i] != pad_len) {
			// 패딩 오류: 복호화 실패
			return msg_len;
		}
	}
	return msg_len - pad_len;
}


int main() {

	int i;
	BYTE p_text[128] = { 0, };
	BYTE key[9] = { 0, };
	BYTE IV[9] = { 0, };
	BYTE c_text[128] = { 0, };
	BYTE d_text[128] = { 0, };
	UINT64 ctr = 0;
	int msg_len;

	/* 평문 입력 */
	printf("평문 입력 : ");
	fgets((char*)p_text, sizeof(p_text), stdin);
	p_text[strcspn((char*)p_text, "\n")] = '\0';

	/* 비밀키 입력 */
	printf("비밀키 입력 : ");
	scanf_s("%8s", key, 9);
	fflush(stdin);

	if (strlen((char*)key) != 8) {
		printf("비밀키는 정확히 8바이트여야 합니다.\n");
		return 1;
	}
	


#if(BLOCK_MODE != 4)
	/* 초기화 벡터 입력 */
	printf("초기화 벡터 입력 : ");
	scanf_s("%8s", IV, 9);
	if (strlen((char*)IV) != 8) {
		printf("초기화 벡터는 정확히 8바이트여야 합니다.\n");
		return 1;
	}

	printf("입력된 key: [%s], IV: [%s]\n", key, IV);
#else
	/* 카운터 입력 */
	printf("ctr 입력: ");
	scanf_s("%llu", &ctr);
#endif

	int real_len = strlen((char*)p_text);

	/* 메시지 길이 계산 및 패딩 추가 */
	int pad_len = BLOCK_SIZE - (real_len % BLOCK_SIZE);
	if (pad_len == 0) pad_len = BLOCK_SIZE;
	msg_len = real_len + pad_len;

	BYTE plain_blk[128] = { 0 };
	memcpy(plain_blk, p_text, real_len);
	apply_padding(plain_blk, real_len, pad_len);

	/* 암호화 */
#if(BLOCK_MODE == 1)
	printf("CBC 암호화");
	DES_CBC_Enc(plain_blk, c_text, IV, key, msg_len); // DES-CBC 암호화
#elif(BLOCK_MODE == 2)
	printf("CFB 암호화");
	DES_CFB_Enc(plain_blk, c_text, IV, key, msg_len); // DES-CFB 암호화
#elif(BLOCK_MODE == 3)
	printf("OFB 암호화");
	DES_OFB_Enc(plain_blk, c_text, IV, key, msg_len); // DES-OFB 암호화
#else
	printf("CTR 암호화");
	DES_CTR_Enc(plain_blk, c_text, key, ctr, msg_len); // DES-CTR 암호화
#endif

	///* 암호문 출력 */
	//printf("\n암호문: ");
	//for (i = 0; i < msg_len; i++)
	//	printf("%c", c_text[i]);
	//printf("\n");

	printf("\n암호문 (hex): ");
	for (i = 0; i < msg_len; i++)
		printf("%02X ", c_text[i]);
	printf("\n");

	/* 복호화 */
#if(BLOCK_MODE == 1)
	printf("CBC 복호화");
	DES_CBC_Dec(c_text, d_text, IV, key, msg_len); // DES-CBC 복호화
#elif(BLOCK_MODE == 2)
	printf("CFB 복호화");
	DES_CFB_Dec(c_text, d_text, IV, key, msg_len); // DES-CFB 복호화
#elif(BLOCK_MODE == 3)
	printf("OFB 복호화");
	DES_OFB_Dec(c_text, d_text, IV, key, msg_len); // DES-OFB 복호화
#else
	printf("CTR 복호화");
	DES_CTR_Dec(c_text, d_text, key, ctr, msg_len); // DES-CTR 복호화
#endif

	int dec_len = remove_padding(d_text, msg_len);
	d_text[dec_len] = '\0'; // 문자열 끝 표시

	///* 복호문 출력 */
	//printf("\n복호문: ");
	//for (i = 0; i < dec_len; i++)
	//	printf("%c", d_text[i]);
	//printf("\n");
	
	printf("\n복호문 (hex): ");
	for (int i = 0; i < dec_len; i++) {
		printf("%02X ", d_text[i]);
	}
	printf("\n");

	printf("복호문 (char): ");
	for (int i = 0; i < dec_len; i++) {
		if (d_text[i] >= 32 && d_text[i] <= 126) // printable ASCII
			printf("%c", d_text[i]);
		else
			printf("."); // 비출력 문자 대체
	}
	printf("\n");

	/* 민감 정보 초기화 */
	memset(key, 0, sizeof(key));
	memset(IV, 0, sizeof(IV));
	memset(&ctr, 0, sizeof(ctr));

	return 0;
}
