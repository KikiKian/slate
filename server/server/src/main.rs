use axum::{Router, routing::get};

#[tokio::main]
async fn main() {
    // create axum router
    let router1 = Router::new()
        .route("/", get(helper))
        .route("/audio", get(audio_get));

    // define the ip  on the port listener (tcp)
    let address = "0.0.0.0:3000";
    let listener = tokio::net::TcpListener::bind(address).await.unwrap();

    // axum serve to launch web server
    axum::serve(listener, router1).await.unwrap()
}

async fn helper() -> &'static str {
    "Helper:
        input audio: /audio "
}

async fn audio_get() -> &'static str {
    "hello - slate"
}
