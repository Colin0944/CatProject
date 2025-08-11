const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0" />
  <title>Cat Feeder</title>
  <style>
    body {
      margin: 20px;
      background-color: #fff;
      font-family: sans-serif;
    }
    h1 {
      background-color: #ccc;
      border-radius: 10px;
      text-align: center;
      box-shadow: 0 4px 6px rgba(0,0,0,0.3);
    }
    .Disttrigger, .FoodLevel, .Sensortriggered {
      text-align: center;
      background-color: white;
      border-radius: 10px;
      box-shadow: 0 4px 6px rgba(0,0,0,0.3);
      padding: 10px;
      margin: 10px;
    }
  </style>
</head>
<body>
  <h1>Cat Feeder</h1>
  <div class="Disttrigger">
    <p>At what distance should the sensor trigger?</p>
    <input type="number" min="5" max="100" autocomplete="on" id="distanceInput">
    <p id="sensorelement">---</p>
  </div>
  <div class="FoodLevel">
    <p>How much food is still there (in percent)?</p>
    <p id="foodpercent">---</p>
  </div>
  <div class="Sensortriggered">
    <p>How many times did the sensor get triggered today</p>
    <p id="foodeaten">---</p>
  </div>

  <script>
    function updateData() {
      fetch('/data')
        .then(res => res.json())
        .then(data => {
          document.getElementById('foodpercent').textContent = data.percent + "%";
          document.getElementById('foodeaten').textContent = data.triggered;
          document.getElementById('sensorelement').textContent = data.distance;
        });
    }

    document.getElementById('distanceInput').addEventListener('change', (e) => {
      fetch('/set?trigger=' + e.target.value);
    });

    setInterval(updateData, 1000);
    updateData();
  </script>
</body>
</html>
)rawliteral";
