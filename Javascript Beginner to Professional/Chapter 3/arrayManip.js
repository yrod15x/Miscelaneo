/* Given an array, manipulate it until it gets transformed.
const theList =
['Laurence', 'Svekis', true, 35, null, undefined, {test: 'one', score: 55}, ['one', 'two']];
theList => [ 'FIRST', 'Svekis', 'MIDDLE', 'Hello Word', 'LAST' ]  */

const theList =
['Laurence', 'Svekis', true, 35, null, undefined, {test: 'one', score: 55}, ['one', 'two']];

theList.pop();
theList.shift();
theList.splice(0, 0, "FIRST");
theList[3] = "Hello Word";
theList[2] = "MIDDLE";
theList.splice(4, 5, "LAST");
 
console.log(theList);