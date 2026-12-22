import os

import requests
import xmltodict
import json
from pprint import pprint

# 날짜 값이 바뀌도록 함수 작성
def get_corona_data(startCreateDt, endCreateDt):
    # 코로나 감염 현황 Open web API
    url = "http://openapi.data.go.kr/openapi/service/rest/Covid19/getCovid19InfStateJson"
    params = {
                'serviceKey':os.environ.get('DATA_GO_KR_SERVICE_KEY', ''),
                'pageNo':'1',
                'numOfRows':10,
                'startCreateDt': startCreateDt, #'20200701',
                'endCreateDt': endCreateDt,# '20200705',
        }
                
    res = requests.get(url, params=params)
   

    # xml to dict
    dict_data = xmltodict.parse(res.text)
    print(dict_data)

    # dict to json
    json_data = json.dumps(dict_data)
    

    # json to dict
    dict_data = json.loads(json_data)
    

    # totalCount로 제대로 데이터가 가져와졌는지 확인하기
    totalCount = dict_data['response']['body']['totalCount']
    # print(totalCount)
    if totalCount == "0" :
        return False



    # 날짜 정보를 담은 리스트 
    # 최근 정보부터 가져와지므로 reverse 사용
    area_data = dict_data['response']['body']['items']['item']
    area_data.reverse()
    
    
    
    # print(area_data)

    return area_data
