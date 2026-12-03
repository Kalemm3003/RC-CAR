#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <ESP32Servo.h>

#define SERVO_PIN 3  // Pin du signal du servo

Servo steeringServo;

// Centre à définir manuellement
const int SERVO_CENTER = 90;       // <-- modifie cette valeur selon ton montage
const int SERVO_MIN = SERVO_CENTER - 10;
const int SERVO_MAX = SERVO_CENTER + 10;

WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);

// --- Page web avec joystick ---
void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<style>
body{margin:0;padding:0;background:#BBB;overflow:hidden}
#info{position:absolute;top:0;width:100%;text-align:center;padding:10px;color:#000}
#container{width:100%;height:100vh;position:relative}
.joystick{width:80px;height:80px;border-radius:50%;position:absolute;opacity:.8}
.base{width:120px;height:120px;border-radius:50%;position:absolute;opacity:.4}
</style>
</head>
<body>
<div id="container"></div>
<div id="info">Touch and drag to move<br><span id='result'></span><br><span id='result2'></span></div>
<script>
function createJoystick(color,baseX,baseY,id,zoneYMin,zoneYMax){
  const container=document.getElementById('container'),
        base=document.createElement('div'),
        stick=document.createElement('div');
  base.className='base'; stick.className='joystick';
  base.style.backgroundColor=color; stick.style.backgroundColor=color;
  container.appendChild(base); container.appendChild(stick);
  let stickX=baseX, stickY=baseY, radius=40, activeTouchId=null;
  function moveElement(el,x,y){el.style.left=x+'px'; el.style.top=y+'px';}
  moveElement(base,baseX-60,baseY-60); moveElement(stick,stickX-40,stickY-40);
  function updatePosition(touchX,touchY){
    stickX=touchX; stickY=touchY;
    const dx=stickX-baseX, dy=stickY-baseY, distance=Math.sqrt(dx*dx+dy*dy);
    if(distance>radius){
      const angle=Math.atan2(dy,dx);
      stickX=baseX+Math.cos(angle)*radius; stickY=baseY+Math.sin(angle)*radius;
    }
    moveElement(stick,stickX-40,stickY-40);
  }
  function distanceToBase(touchX,touchY){const dx=touchX-baseX, dy=touchY-baseY; return Math.sqrt(dx*dx+dy*dy);}
  container.addEventListener('touchstart',e=>{
    e.preventDefault();
    for(let i=0;i<e.touches.length;i++){
      const touch=e.touches[i], touchX=touch.pageX, touchY=touch.pageY;
      if(activeTouchId===null && distanceToBase(touchX,touchY)<250 && touchY>=zoneYMin && touchY<=zoneYMax){
        activeTouchId=touch.identifier; updatePosition(touchX,touchY); break;
      }
    }
  });
  container.addEventListener('touchmove',e=>{
    e.preventDefault();
    for(let i=0;i<e.touches.length;i++){
      const touch=e.touches[i];
      if(touch.identifier===activeTouchId && distanceToBase(touch.pageX,touch.pageY)<250){
        updatePosition(touch.pageX,touch.pageY); break;
      }
    }
  });
  container.addEventListener('touchend',e=>{
    e.preventDefault();
    for(let i=0;i<e.changedTouches.length;i++){
      const touch=e.changedTouches[i];
      if(touch.identifier===activeTouchId){
        activeTouchId=null; stickX=baseX; stickY=baseY; moveElement(stick,stickX-40,stickY-40); break;
      }
    }
  });
  return {deltaX:()=>stickX-baseX, deltaY:()=>stickY-baseY, isActive:()=>activeTouchId!==null};
}

// Création des joysticks
const joystickLeft=createJoystick('orange',200,150,'orange',0,350),
      joystickRight=createJoystick('cyan',200,550,'cyan',350,1000),
      ws=new WebSocket('ws://'+window.location.hostname+':81/');

ws.onopen=()=>{document.getElementById('result').innerHTML='Connected';};
ws.onclose=()=>{document.getElementById('result').innerHTML='Disconnected';};

setInterval(()=>{
  const y2=Math.round(joystickRight.deltaY())*-1;
  if(ws.readyState===WebSocket.OPEN){ ws.send(y2.toString()); }
},50); // 20Hz
</script>
</body>
</html>
  )rawliteral";

  server.send(200, "text/html", html);
}

// --- WebSocket event pour contrôler le servo ---
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  static int lastServoPos = -1;
  if(type == WStype_TEXT) {
    int val = atoi((char*)payload);  // valeur du joystick

    // Deadzone
    if (abs(val) < 2) val = 0;

    // Servo limité à ±10° autour du centre
    int servoPos = SERVO_CENTER + val / 4; // Ajuste la sensibilité si nécessaire
    servoPos = constrain(servoPos, SERVO_MIN, SERVO_MAX);

    if (lastServoPos < 0 || abs(servoPos - lastServoPos) > 0) {
      steeringServo.write(servoPos);
      lastServoPos = servoPos;
    }
  }
}

void setup() {
  Serial.begin(115200);

  // Servo
  steeringServo.attach(SERVO_PIN, 500, 2400);
  steeringServo.write(SERVO_CENTER); // Centre direct au démarrage
  delay(150);                        // Stabilisation
  steeringServo.write(SERVO_CENTER); // Sécurité

  // WiFi AP
  WiFi.mode(WIFI_AP);
  WiFi.softAP("CAR-RC", "12345678");
  Serial.println("AP started, IP: " + WiFi.softAPIP().toString());

  // Serveur web
  server.on("/", handleRoot);
  server.begin();

  // WebSocket
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
}

void loop() {
  server.handleClient();
  webSocket.loop();
}

