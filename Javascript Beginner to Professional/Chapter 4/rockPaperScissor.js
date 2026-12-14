const options = ['rock', 'paper', 'scissors'];

let player1 = {
    option:"",
    winning: 0
};
let player2 = {
    option:"",
    winning: 0
};
let rounds = 0;

let game = setInterval(() => {
    player1.option = options[Math.floor(Math.random() * options.length)];
    player2.option = options[Math.floor(Math.random() * options.length)];
    if(player1.option === 'rock' && player2.option === 'scissors'){
        console.log(`Player 1 wins ${player1.option} beats ${player2.option}`);
        player1.winning += 1;
    }
    else if(player1.option === 'rock' && player2.option === 'paper'){
        console.log(`Player 2 wins ${player2.option} beats ${player1.option}`);
        player2.winning += 1;
    }
    else if(player1.option ===  player2.option){
        console.log(`It is a tie ${player1.option} and ${player2.option}`);
        rounds--;
    }
    else if(player1.option === 'paper' && player2.option === 'rock'){
        console.log(`Player 1 wins ${player1.option} beats ${player2.option}`);
        player1.winning += 1;
    }
    else if(player1.option === 'paper' && player2.option === 'scissors'){
        console.log(`Player 2 wins ${player2.option} beats ${player1.option}`);
        player2.winning += 1;
    }
    else if(player1.option === 'scissors' && player2.option === 'paper'){
        console.log(`Player 1 wins ${player1.option} beats ${player2.option}`);
        player1.winning += 1;
    }
    else if(player1.option === 'scissors' && player2.option === 'rock'){
        console.log(`Player 2 wins ${player2.option} beats ${player1.option}`);
        player2.winning += 1;
    }
    rounds++;
    if(rounds === 5){
        if(player1.winning > player2.winning){
            console.log(`Player 1 has won ${player1.winning} to ${player2.winning}.`);
        }
        else{
            console.log(`Player 2 has won ${player2.winning} to ${player2.winning}.`);
        }
        clearInterval(game);
    }
}, 1000);