#[tokio::main]
async fn main() {
    // create axum router
    let router1 = Router::new().route("/audio", get(audio_get));

    // define the ip  on the port listener (tcp)
    let address = "0.0.0.0:3000";
}
async fn wav_get() {
    println!("hello world!");
}
