/* Programa que simula una bola mágica para practicar el condicional switch  */

const questions = [
    "Will I actually get up and do something with my day?",
    "Will I marry a millionaire?",
    "Will Angeline Jolie marry me?",
    "Will I bump into Brad Pitt today?",
    "Will my crush walk by my window today?",
    "Will I live next to Eddie Murphy?",
    "Will I be a boss like steve corell in The Office?",
    ];

const answers = [
    "No, you are too lazy",
    "You won't even marry",
    "Again, you are too ugly",
    "You are too broke to take a bus",
    "You live under a bridge",
    "Not in your wildest dreams",
    "Your parents support you",
    ];
    
let numQuest = Math.floor(Math.random() * questions.length - 1);

switch(numQuest){
    case 0:
    console.log(questions[0]);
    console.log(answers[0]);
    break;
    case 1:
    console.log(questions[1]);
    console.log(answers[1]);
    break;
    case 2:
    console.log(questions[2]);
    console.log(answers[2]);
    break;
    case 3:
    console.log(questions[3]);
    console.log(answers[3]);
    break;
    case 4:
    console.log(questions[4]);
    console.log(answers[4]);
    break;
    case 5:
    console.log(questions[5]);
    console.log(answers[5]);
    break;
    case 6:
    console.log(questions[6]);
    console.log(answers[6]);
    break;
    default:
        console.log("You are dumb!");   
}

