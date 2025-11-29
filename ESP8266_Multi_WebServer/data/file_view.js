const fileContentDisplay = document.getElementById("space");
let receivingFile = false;
let receivedContent = "";

const socket = new WebSocket("ws://" + location.hostname + ":81");
socket.binaryType = "arraybuffer";

socket.onopen = function (e) {
  socket.send("Connect " + new Date());
  console.log("[open] Connection established. Ready to receive file content.");
};

socket.onmessage = function (event) {
  const data = event.data;

  if (typeof data === "string") {
    if (data.startsWith("Requesting File:")) {
      receivingFile = true;
      receivedContent = [];
    }

    if (data === "EOF_SENT") {
      receivingFile = false;

      if (receivedContent.length === 0) {
        fileContentDisplay.textContent = "Error: File Not Found.";
      } else {
        const finalBlob = new Blob(receivedContent);

        const reader = new FileReader();
        reader.onload = function () {
          fileContentDisplay.innerHTML = `<pre>${reader.result}</pre>`;
          console.log("File transfer complete. Displayed as text.");
        };
        reader.readAsText(finalBlob);
      }
      return;
    }

    if (data === "File Not Found.") {
      receivedContent = [];
    }
  } else if (data instanceof ArrayBuffer) {
    if (receivingFile) {
      receivedContent.push(data);
    } else {
      console.log("Received unrequested binary data.");
    }
  }
};

socket.onerror = function (error) {
  console.error(`[error] WebSocket Error: ${error.message}`);
  fileContentDisplay.textContent =
    "Error connecting to the server or retrieving the file.";
};

function getFileName() {
  var filename = document.getElementById("exception").value;

  if (!filename.startsWith("/")) {
    filename = "/" + filename;
  }

  receivingFile = true;
  receivedContent = [];

  console.log("File to be Fetched: " + filename);
  if (socket.readyState == WebSocket.OPEN) {
    socket.send(filename);
    fileContentDisplay.textContent = `Requesting file: '${filename}'...`;
  } else {
    console.log("Error: Connection was closed.");
    fileContentDisplay.textContent =
      "Error: WebSocket connection is not open. Please refresh.";
  }
}
