# 웹응용프로그래밍 (2024-2)

## hw03-php-mysql
과제 목록을 추가·조회·삭제하는 PHP 페이지입니다 (`mid2.php`). 추가할 때는 `mysqli` prepared statement로 같은 과제명을 확인합니다. 삭제 쿼리는 아직 문자열을 이어 붙이는 방식이라 prepared statement로 바꿔야 합니다.

```bash
mysql -u root < schema.sql
php -S localhost:8000
```
