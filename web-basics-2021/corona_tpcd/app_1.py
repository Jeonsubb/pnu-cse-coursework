from flask import Flask, render_template
import corona_data_1

# 앱 생성
app = Flask(__name__)

#url 라우터
@app.route('/')
def index():

        data = corona_data.get_corona_data(start_str,end_str)
        print(data)
   
    

        return render_template('index.html', data=data)

# 메인 영역
if __name__ == "__main__":
    app.run(debug=True)