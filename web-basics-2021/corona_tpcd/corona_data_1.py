import requests
import xmltodict
import json
from pprint import pprint


def get_corona_data():
    url = "https://nip.kdca.go.kr/irgd/cov19stats.do?list=all"
    params = {
                
                'pageNo':'1',
                'numOfRows':10,
              }
                
    res = requests.get(url, params=params)
    # print(res.url)
    # print(res.text)

    # xml to dict
    dict_data = xmltodict.parse(res.text)
    print(dict_data)

    # dict to json
    json_data = json.dumps(dict_data)
    # print(json_data, type(json_data))

    # json to dict
    dict_data = json.loads(json_data)
    # print(dict_data, type(dict_data))
    # pprint(dict_data['response']['body']['items']['item'])

    # totalCount로 제대로 데이터가 가져와졌는지 확인하기
    totalCount = dict_data['response']['body']['totalCount']
    # print(totalCount)
    if totalCount == "0" :
        return False



    # 지역 정보를 담은 리스트
    area_data = dict_data['response']['body']['items']['item']
    
    
    
    
    # print(area_data)

    return area_data
