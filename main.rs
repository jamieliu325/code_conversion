use std::time::Instant;

#[inline(always)]
struct LCG {
    state: u32,
}

impl LCG {
    #[inline(always)]
    fn new(seed: u32) -> Self {
        Self { state: seed }
    }
    #[inline(always)]
    fn next_u32(&mut self) -> u32 {
        const A: u32 = 1_664_525;
        const C: u32 = 1_013_904_223;
        self.state = self.state.wrapping_mul(A).wrapping_add(C);
        self.state
    }
}

#[inline(always)]
fn max_subarray_sum(n: usize, seed: u32, min_val: i128, max_val: i128) -> i128 {
    let mut lcg = LCG::new(seed);
    let range = (max_val - min_val + 1) as u128;

    let mut best: i128 = i128::MIN;
    let mut cur: i128 = 0;

    for _ in 0..n {
        let r = (lcg.next_u32() as u128) % range;
        let x = min_val + r as i128;
        // Kadane's algorithm (streaming)
        let t = cur + x;
        if x > t {
            cur = x;
        } else {
            cur = t;
        }
        if cur > best {
            best = cur;
        }
    }
    best
}

#[inline(always)]
fn total_max_subarray_sum(n: usize, initial_seed: u32, min_val: i128, max_val: i128) -> i128 {
    let mut total: i128 = 0;
    let mut seeder = LCG::new(initial_seed);
    for _ in 0..20 {
        let seed = seeder.next_u32();
        total += max_subarray_sum(n, seed, min_val, max_val);
    }
    total
}

fn main() {
    // Parameters
    let n: usize = 10000;
    let initial_seed: u32 = 42;
    let min_val: i128 = -10;
    let max_val: i128 = 10;

    // Timing
    let start = Instant::now();
    let result = total_max_subarray_sum(n, initial_seed, min_val, max_val);
    let secs = start.elapsed().as_secs_f64();

    println!("Total Maximum Subarray Sum (20 runs): {}", result);
    println!("Execution Time: {:.6} seconds", secs);
}