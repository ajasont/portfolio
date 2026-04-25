const FACTS = [
  { cat: "Music",       text: "Kendrick Lamar became the first rapper to win the Pulitzer Prize for Music in 2018 for his album 'DAMN.' — recognized for its 'virtuosic song collection unified by its vernacular authenticity.'" },
  { cat: "Music",       text: "Miles Davis's 'Kind of Blue' (1959) is the best-selling jazz album of all time and fundamentally changed the language of jazz by introducing modal improvisation." },
  { cat: "Music",       text: "The Apollo Theater in Harlem launched the careers of Ella Fitzgerald, James Brown, Stevie Wonder, and Michael Jackson at its legendary Amateur Night." },
  { cat: "Sports",      text: "Jesse Owens won four gold medals at the 1936 Berlin Olympics, directly dismantling Hitler's claims of Aryan racial superiority on the world stage." },
  { cat: "Sports",      text: "Simone Biles is the most decorated gymnast in World Championship history, with 30 world championship medals, and is widely considered the greatest gymnast of all time." },
  { cat: "Literature",  text: "Toni Morrison became the first African American to win the Nobel Prize in Literature in 1993, honored for novels like 'Beloved,' 'Song of Solomon,' and 'The Bluest Eye.'" },
  { cat: "Literature",  text: "Langston Hughes was a central figure of the Harlem Renaissance whose poetry captured the joys, sorrows, and dreams of African American life with unmatched directness." },
  { cat: "History",     text: "The Haitian Revolution (1791–1804) was the only successful slave revolution in world history, founding Haiti as the first Black republic." },
  { cat: "History",     text: "Harriet Tubman made 13 missions to rescue approximately 70 enslaved people and later said, 'I never ran my train off the track and I never lost a passenger.'" },
  { cat: "Business",    text: "Madam C.J. Walker became the first self-made female millionaire in America — of any race — building a hair care empire and employing thousands of Black women." },
  { cat: "Business",    text: "Berry Gordy turned an $800 loan into Motown Records, making it the largest Black-owned business in the United States for many years." },
  { cat: "Heritage",    text: "Juneteenth marks the 1865 day enslaved people in Galveston, Texas finally learned of their freedom — more than two years after the Emancipation Proclamation was issued." },
  { cat: "Heritage",    text: "The Great Migration (1910–1970) saw six million African Americans leave the rural South for Northern cities, reshaping American politics, music, labor, and culture." },
  { cat: "Science",     text: "Dr. Charles Drew pioneered blood banking techniques and plasma preservation — his work during World War II saved tens of thousands of lives." },
  { cat: "Science",     text: "Katherine Johnson, Dorothy Vaughan, and Mary Jackson — NASA mathematicians — were essential to early U.S. spaceflight, calculating trajectories for the first American astronauts." },
];

function getRandomFact() {
  return FACTS[Math.floor(Math.random() * FACTS.length)];
}
