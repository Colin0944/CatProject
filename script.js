
let Foodmaxlevel = 123;
let currentfoodlevel = 16;
let foodpercent = (currentfoodlevel / Foodmaxlevel) * 100;
let foodeaten = 0;
let sensortriggered = 0;
let Nottrigger = 10

Notification.requestPermission()

const foodeatenElement = document.getElementById('foodeaten');
foodeatenElement.textContent = foodeaten;

const foodpercentElement = document.getElementById('foodpercent');
foodpercentElement.textContent = foodpercent.toFixed(0) + "%";

const sensorelement = document.getElementById('sensorelement');
const distanceInput = document.querySelector('.Disttrigger input[type="number"]');

sensorelement.textContent = sensortriggered;

distanceInput.addEventListener('input', (event) => {
    const inputValue = event.target.value;
    sensorelement.textContent = inputValue;
});

function updateVariable() {
    const userInput = document.getElementById('Notfication').value;
    Nottrigger = parseInt(userInput, 10);
    alert('The notifications will now trigger under ' + Nottrigger + ' percent!!')
}

function Checkfoodlevel() {
    if(foodpercent < Nottrigger) {
    new Notification('Low on food', { body: 'You are running low on food!' });
    }
}

setInterval(Checkfoodlevel, 2000);