//키 입력
//JavaScript를 통해 3가지 이상의 동적 기능 제공
const vaccinecentersURL = 'https://api.odcloud.kr/api/15077586/v1/centers?page=1&perPage=10&serviceKey=YOUR_SERVICE_KEY';

const input = document.getElementById('input');
const button = document.getElementById('button');
const list = document.getElementById('list');
const googleMap = document.getElementById('googleMap');

var map;
var jsonData;
var makers;

// initialize googleMap
function initMap() {
  // 첫 위치(부산대학교)
  var centerofKorea = { lat: 35.233332, lng: 129.079425 };
  // set center of the map at centerofKorea.
  map = new google.maps.Map(googleMap, {
    zoom: 10,
    center: centerofKorea
  });
  markers = new google.maps.Marker({
    position: centerofKorea,
    map: map
  });

}

 
//open api 값 받아오기(JavaScript - jQuery)
//코드 작성
//예방접종센터 조회 Open web API
// 에러 처리
var settings = {
  "url": "https://api.odcloud.kr/api/15077586/v1/centers?page=1&perPage=10&serviceKey=YOUR_SERVICE_KEY",
  "method": "GET",
  "timeout": 0,

  success : function(data){
    alert("성공입니다!!");

  },

  error : function(){
    alert("오류입니다!!")
  }


};
//JavaScript를 통해 3가지 이상의 동적 기능 제공
$(document).ready(function(){
  $.ajax(settings).done(function (response) {
    console.log(response);


    for(var i =0;i<10;i++){
      new google.maps.Marker({
        position : {
          lat : parseInt(response.data[i].lat) ,
          lng : parseInt(response.data[i].lng)
        },
        map : map,
        label : response.data[i].centerName 
      });
      
    }

      
  });
});  

