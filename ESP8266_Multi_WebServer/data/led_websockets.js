var r_led_state = false;
var g_led_state = false;
var b_led_state = false;
var rainbow_state = false;

let red = "\u{1F7E5}";
let green = "\u{1F7E9}";
let blue = "\u{1F7E6}";
let rain = "\u{1F308}";

var connection = new WebSocket("ws://" + location.hostname + ":81", [
  "arduino",
]);
connection.onopen = function () {
  connection.send("Connect " + new Date());
};
connection.onerror = function (error) {
  console.log("WebSocket Error ", error);
};
connection.onmessage = function (e) {
  console.log("Server: ", e.data);
};
connection.onclose = function () {
  console.log("WebSocket connection closed");
};

function sendLED(value) {
  var state;
  var led;
  var to_send;
  var first_led;
  if (rainbow_state == true) {
    sendRainBow();
  }
  if (value == "red") {
    var r_l = document.getElementById("r");
    var g_l = document.getElementById("g");
    var b_l = document.getElementById("b");
    to_send = !r_led_state;
    if (to_send) {
      r_l.value = "Turn Red LED Off";
      g_l.value = green + " Turn Green LED On";
      b_l.value = blue + " Turn Blue LED On";
      state = "On";
      r_led_state = true;
    } else {
      r_l.value = red + " Turn Red LED On";
      state = "Off";
      r_led_state = false;
    }
    led = "Red";
    first_led = "R";
  } else if (value == "green") {
    var r_l = document.getElementById("r");
    var g_l = document.getElementById("g");
    var b_l = document.getElementById("b");
    to_send = !g_led_state;
    if (to_send) {
      g_l.value = "Turn Green LED Off";
      r_l.value = red + " Turn Red LED On";
      b_l.value = blue + " Turn Blue LED On";
      state = "On";
      g_led_state = true;
    } else {
      g_l.value = green + " Turn Green LED On";
      state = "Off";
      g_led_state = false;
    }
    led = "Green";
    first_led = "G";
  } else if (value == "blue") {
    var r_l = document.getElementById("r");
    var g_l = document.getElementById("g");
    var b_l = document.getElementById("b");
    to_send = !b_led_state;
    if (to_send) {
      b_l.value = "Turn Blue LED Off";
      r_l.value = red + " Turn Red LED On";
      g_l.value = green + " Turn Green LED On";
      state = "On";
      b_led_state = true;
    } else {
      b_l.value = blue + " Turn Blue LED On";
      state = "Off";
      b_led_state = false;
    }
    led = "Blue";
    first_led = "B";
  }

  to_send = led + " is " + state;
  console.log("Console: " + to_send);
  to_send = first_led + " " + state;
  connection.send(to_send);
}

function sendRainBow() {
  var mess = document.getElementById("rb");
  var r_l = document.getElementById("r");
  var g_l = document.getElementById("g");
  var b_l = document.getElementById("b");
  var message;
  var to_send;
  rainbow_state = !rainbow_state;
  r_led_state = false;
  b_led_state = false;
  g_led_state = false;
  r_l.value = red + " Turn Red LED On";
  g_l.value = green + " Turn Green LED On";
  b_l.value = blue + " Turn Blue LED On";
  if (rainbow_state == true) {
    message = "Rainbow is On";
    mess.value = "Turn Rainbow Off";
    to_send = "A On";
  } else if (rainbow_state == false) {
    message = "Rainbow is Off";
    mess.value = rain + " Turn Rainbow On";
    to_send = "A Off";
  }

  console.log(message);
  connection.send(to_send);
}
