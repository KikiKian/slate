use axum::{Router, body::Bytes, extract::DefaultBodyLimit, routing::get};
use tokio::fs;

pub mod whisper;

#[tokio::main]
async fn main() {
    // create axum router
    let router1 = Router::new()
        .route("/", get(helper))
        .route("/audio", get(fetch_audio))
        .layer(DefaultBodyLimit::max(50 * 1024 * 1024));

    // define the ip  on the port listener (tcp)
    let address = "0.0.0.0:3000";
    let listener = tokio::net::TcpListener::bind(address).await.unwrap();

    // axum serve to launch web server
    axum::serve(listener, router1).await.unwrap()
}

// helper function for '/' enpoint
async fn helper() -> &'static str {
    return "Helper:
        input audio: /audio ";
}

async fn fetch_audio(body: Bytes) -> &'static str {
    println!("recieved {} bytes from wav", body.len());

    //save raw bytes from the Pi's output.wav
    fs::write("recording.wav", &body).await.unwrap();

    return "WAV Saved!";
}

//outputs mutable string ( -> String)
async fn whisper() -> String {
    let temp = String::new();
    return temp;
}
