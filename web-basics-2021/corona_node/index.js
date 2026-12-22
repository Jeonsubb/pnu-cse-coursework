//NOdeJs 활용
const express = require('express')
const app = express()
const port = 3000

app.use(express.static('public'))

app.get('/', (req, res) => res.send('Hello World!'))

//NodeJs - Request
app.get('/vc', function(req,res){
   //request  정보
   var request = require('request');
var options = {
  'method': 'GET',
  'url': 'https://api.odcloud.kr/api/15077586/v1/centers?page=1&perPage=10&serviceKey=YOUR_SERVICE_KEY',
  'headers': {
  }
};
request(options, function (error, response) {
  if (error) throw new Error(error);
  console.log(response.body);
});

})

app.get('/Path1', function (req, res) {
        res.send("GET Path1");
    })
app.get('/Path2', function(req,res) {
        res.send("GET Path2 : " + Date());
    })
app.put('/Path1', function (req, res) {
        res.send("PUT Path1");
    })


app.listen(port, () => console.log(`Example app listening at http://localhost:${port}`))