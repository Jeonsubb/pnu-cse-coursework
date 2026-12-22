<?php
// 데이터베이스 연결 설정
$servername = "localhost";
$username = "root"; // 데이터베이스 사용자 이름
$password = ""; // 데이터베이스 비밀번호
$dbname = "webapp";    // 데이터베이스 이름
$err = "";  // 에러 메시지

// 데이터베이스 연결
$conn = new mysqli($servername, $username, $password, $dbname);

//연결 확인
if ($conn->connect_error) {
    die("Connection failed: " . $conn->connect_error);
}


// 과제 추가 처리
if ($_SERVER["REQUEST_METHOD"] == "POST" && $_POST['action'] == 'add') {
    $taskName = $_POST['task-name'];
    $subjectName = $_POST['subject-name'];
    $dueDate = $_POST['due'];

   
    $checkQuery = "SELECT * FROM tasks WHERE name = ?";
    $stmt = $conn->prepare($checkQuery);
    $stmt->bind_param("s", $taskName);
    $stmt->execute();
    $result = $stmt->get_result();

    if ($result->num_rows > 0) {
       
        $err = "이미 같은 과제명이 등록되어 있습니다.";
    } else {
        
        $insertQuery = "INSERT INTO tasks (name, subject, due) VALUES (?, ?, ?)";
        $stmt = $conn->prepare($insertQuery);
        $stmt->bind_param("sss", $taskName, $subjectName, $dueDate);

        if (!$stmt->execute()) {
            $err = "과제 추가 중 오류가 발생했습니다: " . $stmt->error;
        }
    }
}

// 과제 삭제 처리
if ($_SERVER["REQUEST_METHOD"] == "POST"  && $_POST['action'] == 'delete' ) {     // 조건문 보완 필요
    $taskId = $_POST['task-id'];
    $sql = "DELETE FROM tasks WHERE id = $taskId";

    if ($conn->query($sql) === TRUE) {
        echo "Record deleted successfully";
    } else {
        echo "Error deleting record: " . $conn->error;
    }
}

// 정렬 기준 및 순서 설정
$sortBy = "";
$sortOrder = "";


// 과제 목록 불러오기
$tasks = [];    // 2차원 배열
$sql = "SELECT * FROM tasks";
$result = $conn->query($sql);

if ($result->num_rows > 0) {
    while ($row = $result->fetch_assoc()) {
        $tasks[] = $row;
    }
}


?>
<!DOCTYPE html>
<html lang="ko">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>과제 관리 페이지</title>
    <style>
        /* 기본 스타일 */
        body {
            margin: 0;
            padding: 20px;
        }
        form, .filters {
            margin-bottom: 20px;
        }
        input, select {
            margin-right: 10px;
        }
        ul {
            list-style-type: none;
            padding: 0;
        }
        li {
            margin-bottom: 10px;
            padding: 10px;
            border: 1px solid #ccc;
            display: flex;
            justify-content: space-between;
        }
        li:nth-child(even) {
            background-color: lightblue;
        }
    </style>
    <script>
        // PHP에서 전달된 JSON 데이터를 자바스크립트 객체로 변환
        const tasks = <?php echo json_encode($tasks); ?>;

        // PHP에서 생성한 에러 메시지를 경고창으로 띄워주는 함수
        function makeAlert()    
        {
            var err = "<?php echo $err;?>";
            if (err.length > 0)
            {
                window.alert(err);
                return;
            }
        }

        // 과제 목록을 화면에 표시하는 함수
        function renderTasks() {
            const taskList = document.getElementById('task-list');
            taskList.innerHTML = '';

            // 과제 목록을 화면에 추가
            for (let index = 0; index < tasks.length; index++) {
                const task = tasks[index];
                const listItem = document.createElement('li');
                
                const dueDateString = new Date(task.due).toLocaleDateString();
                let output = '<div><strong>' + task.name + '</strong> (' + task.subject + ') - 마감: ' + dueDateString + '</div>';
                output += '<div><form method="post" action="mid2.php">';
                output += '<input type="hidden" name="action" value="delete">';     // 삭제 요청 구별을 위한 값
                output += '<input type="hidden" name="task-id" value="' + task.id + '">'; // 삭제하는 과제 구별을 위한 값
                output += '<button type="submit">삭제</button>';
                output += '</form></div>';
                listItem.innerHTML = output;
                taskList.appendChild(listItem);
            }
        }

        function applySorting() {
            const sortBy = document.getElementById('sort-by').value;
            const sortOrder = document.getElementById('sort-order').value;

            // 현재 페이지를 다시 로드하면서 정렬 기준과 순서를 URL에 추가하여 GET 방식으로 요청
            window.location.href = `?sortBy=${sortBy}&sortOrder=${sortOrder}`;
        }

        function start() {
            // 정렬 기준 변경 시 다시 렌더링
            document.getElementById('sort-by').addEventListener('change', applySorting);
            document.getElementById('sort-order').addEventListener('change', applySorting);

            makeAlert();   // 경고창 출력
            renderTasks(); // 초기 렌더링
        }
    </script>
</head>
<body onload="start()">
    <h1>과제 관리</h1>
    <form id="task-form" method="post" action="mid2.php">
        <input type="hidden" name="action" value="add">
        <input type="text" id="task-name" name="task-name" placeholder="과제명" required>
        <input type="text" id="subject-name" name="subject-name" placeholder="과목명" required>
        <input type="date" id="due" name="due" required>
        <button type="submit">추가</button>
    </form>

    <div class="filters">
        <label>정렬 기준:</label>
        <select id="sort-by">
            <option value="due" <?php echo $sortBy === 'due' ? 'selected' : ''; ?>>마감일</option>
            <option value="name" <?php echo $sortBy === 'name' ? 'selected' : ''; ?>>과제명</option>
            <option value="subject" <?php echo $sortBy === 'subject' ? 'selected' : ''; ?>>과목명</option>
        </select>

        <label>정렬 순서:</label>
        <select id="sort-order">
            <option value="asc" <?php echo $sortOrder === 'asc' ? 'selected' : ''; ?>>오름차순</option>
            <option value="desc" <?php echo $sortOrder === 'desc' ? 'selected' : ''; ?>>내림차순</option>
        </select>
    </div>

    <div id="task-list-container">
        <h2>과제 목록</h2>
        <ul id="task-list"></ul>
    </div>
</body>
</html>
