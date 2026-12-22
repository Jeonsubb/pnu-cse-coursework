from flask import Flask, render_template
import corona_data
from datetime import date, timedelta


# 앱 생성
app = Flask(__name__)

#url 라우터
@app.route('/')
#한 달간의 정보를 받아오기 위한 함수 
def index():

    

    now = date.today()

    start = now - timedelta(days=31)
    end = now
    start_str = start.strftime("%Y%m%d")
    end_str = end.strftime("%Y%m%d")
    

    
    data = corona_data.get_corona_data(start_str,end_str)
    print(data)
   
    

    return render_template('index.html', data=data)
    

# 메인 영역
if __name__ == "__main__":
    app.run(debug=True)