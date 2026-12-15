use std::intrinsics::ptr_guaranteed_cmp;

use whisper_rs::{FullParams, SamplingStrategy, WhisperContext, WhisperContextParameters};

fn load_wav_16k_mono(path: &str) -> Vec<f32> {
    // Open the WAV file and check its audio format.
    let mut reader = hound::WavReader::open(path).expect("failed to open wav");
    let spec = reader.spec();
    assert_eq!(spec.sample_rate, 16_000, "expected 16 kHz audio");
    assert_eq!(spec.channels, 1, "expected mono audio");

    // Convert each 16-bit integer sample into a float between -1.0 and 1.0.
    let mut float_samples = Vec::new();
    let max_value = i16::MAX as f32; // 32767.0

    for result in reader.samples::<i16>() {
        let int_sample = result.expect("invalid sample");
        let normalized = int_sample as f32 / max_value;
        float_samples.push(normalized);
    }

    return float_samples;
}

fn transcribe(float_samples: Vec<f32>) -> &str {
    let str temp = "hello";
    return temp;
}
