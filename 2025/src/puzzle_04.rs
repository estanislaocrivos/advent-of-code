use std::usize;

const DEBUG_LOG_EN: bool = true;
const TEST_EXAMPLE: bool = true;

macro_rules! puzzle_input {
    () => {
        if TEST_EXAMPLE {
            include_str!("../resources/puzzle_04_input_example.txt")
        } else {
            include_str!("../resources/puzzle_04_input.txt")
        }
    };
}

pub fn puzzle_04_01() {
    let rolls_racks = puzzle_input!();

    let mut adj_roll_counter = 0;
    let mut accessible_rolls = 0;
    for rack in rolls_racks.lines() {
        for (roll_idx, roll) in rack.chars().enumerate() {
            if roll == '@' {
                // println!("On rack {} position {} found a roll", rack, roll);
                adj_roll_counter += 1;
            } else if roll == '.' {
                if adj_roll_counter > 0 && adj_roll_counter < 4 {
                    println!(
                        "On rack {} position {} found an accesible roll",
                        rack, roll_idx
                    );
                    accessible_rolls += adj_roll_counter;
                }
                adj_roll_counter = 0;
            }
        }
        adj_roll_counter = 0;
    }
    println!("{}", accessible_rolls);
}

pub fn puzzle_04_02(){
    let mut h = 1;
    println!("The value of h is: {h}");
}
