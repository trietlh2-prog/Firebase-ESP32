
const firebaseConfig = {
    apiKey: "AIzaSyDRTSimwLqKsbfeZikNMvhRNt15HhFHMTg",
    authDomain: "iot-cb-js.firebaseapp.com",
    projectId: "iot-cb-js",
    storageBucket: "iot-cb-js.firebasestorage.app",
    messagingSenderId: "939614280485",
    appId: "1:939614280485:web:b333a77f4f70f6ecc758cc"
  };

//Khai báo biến và liên kết thẻ bên HTML

const light01_on = document.getElementById("light01_on");
const light01_off = document.getElementById("light01_off");
const light01 = document.getElementById("light01");

const light02_on = document.getElementById("light02_on");
const light02_off = document.getElementById("light02_off");
const light02 = document.getElementById("light02");

const light03_on = document.getElementById("light03_on");
const light03_off = document.getElementById("light03_off");
const light03 = document.getElementById("light03");


const light04_on = document.getElementById("light04_on");
const light04_off = document.getElementById("light04_off");
const light04 = document.getElementById("light04");



// Initialize Firebase
firebase.initializeApp(firebaseConfig);

// Initialize Realtime Database and get a reference to the service
const database = firebase.database();


//Update data from firebase
const Temp = document.getElementById("Temp");
database.ref("/TT_IoT/Temp").on("value", function(snapshot){
    let t = snapshot.val();
    Temp.innerHTML = t;

    console.log(t);
})

const Hum = document.getElementById("Hum");
database.ref("/TT_IoT/Hum").on("value", function(snapshot){
    let h = snapshot.val();
    Hum.innerHTML = h;

    console.log(h);
})

//database.ref("/TT_IoT/BULB_01").on("value", function(snapshot){
//    let t = snapshot.val();
//    if(t==0)
//        light01.src = "./img/light_bulb_off.png";
//    else 
//        light01.src = "./img/light_bulb_on.png";
//})

database.ref("/TT_IoT").on("value", function(snapshot){
    let t = snapshot.val(); //Array = {key: value, key:value}
    console.log(t); 

    if(t["BULB_01"]==0)
        light01.src = "./img/light_bulb_off.png";
    else 
        light01.src = "./img/light_bulb_on.png";
})

database.ref("/TT_IoT").on("value", function(snapshot){
    let t = snapshot.val(); //Array = {key: value, key:value}
    console.log(t); 

    if(t["BULB_02"]==0)
        light02.src = "./img/light_bulb_off.png";
    else 
        light02.src = "./img/light_bulb_on.png";
})

database.ref("/TT_IoT").on("value", function(snapshot){
    let t = snapshot.val(); //Array = {key: value, key:value}
    console.log(t); 

    if(t["BULB_03"]==0)
        light03.src = "./img/light_bulb_off.png";
    else 
        light03.src = "./img/light_bulb_on.png";
})

database.ref("/TT_IoT").on("value", function(snapshot){
    let t = snapshot.val(); //Array = {key: value, key:value}
    console.log(t); 

    if(t["BULB_04"]==0)
        light04.src = "./img/light_bulb_off.png";
    else 
        light04.src = "./img/light_bulb_on.png";
})




//xử lí sau khi click   
light01_on.onclick = function() {
    light01.src = "./img/light_bulb_on.png";
    
    //Update to Firebase
    database.ref("/TT_IoT").update({
        "BULB_01" : 1
    })
}

light01_off.onclick = function() {
    light01.src="./img/light_bulb_off.png";

    //Update to Firebase
    database.ref("/TT_IoT").update({
        "BULB_01" : 0
    })
}
//light 2
light02_on.onclick = function() {
    light02.src = "./img/light_bulb_on.png";
    
    //Update to Firebase
    database.ref("/TT_IoT").update({
        "BULB_02" : 1
    })
}

light02_off.onclick = function() {
    light02.src="./img/light_bulb_off.png";

    //Update to Firebase
    database.ref("/TT_IoT").update({
        "BULB_02" : 0
    })
}
//light 3
light03_on.onclick = function() {
    light03.src = "./img/light_bulb_on.png";
    
    //Update to Firebase
    database.ref("/TT_IoT").update({
        "BULB_03" : 1
    })
}

light03_off.onclick = function() {
    light03.src="./img/light_bulb_off.png";

    //Update to Firebase
    database.ref("/TT_IoT").update({
        "BULB_03" : 0
    })
}
//light 4
light04_on.onclick = function() {
    light04.src = "./img/light_bulb_on.png";
    
    //Update to Firebase
    database.ref("/TT_IoT").update({
        "BULB_04" : 1
    })
}

light04_off.onclick = function() {
    light04.src="./img/light_bulb_off.png";

    //Update to Firebase
    database.ref("/TT_IoT").update({
        "BULB_04" : 0
    })
}


