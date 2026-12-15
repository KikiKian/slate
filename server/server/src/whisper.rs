use hound;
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

// takes path to model and the formatted audio -> transcription
fn transcribe(model_path: &str, float_samples: Vec<f32>) -> String {
    let mut transcription = String::new();

    // load GGML/GGUF model context
    let ctx = WhisperContext::new_with_params(model_path, WhisperContextParameters::default())
        .expect("failed to load model");

    let mut state = ctx.create_state().expect("failed to create state");

    // set params & param configs
    let mut params = FullParams::new(SamplingStrategy::Greedy { best_of: 1 });
    params.set_print_special(false);
    params.set_print_progress(false);
    params.set_print_realtime(false);
    params.set_print_timestamps(false);

    // pass 16kHz f32 slice into model (ctx)
    state
        .full(params, &float_samples)
        .expect("failed to run model");

    // iterate over transcribed segments
    for segment in state.as_iter() {
        transcription.push_str(segment.to_str().expect("failed to get segment text"));
    }

    return transcription;
}
