<?php
// -----------------------------------------------------------------------------
// remote_match.php - TeamViewer-style matching server for MyCAM2 remote support.
//
// Upload this single file to worldtek.co.kr (document root). No database is
// required: records are kept as small JSON files under a data/ folder next to
// this script. Every record expires 10 minutes after it was last written and is
// cleaned up on the next request.
//
// API (action is taken from GET or POST):
//   action=issue&code=123456
//       Technician registers a freshly issued code.   -> {"status":"waiting"}
//   action=register&code=123456&host=0.tcp.jp.ngrok.io&port=14532
//       Customer publishes the ngrok address.          -> {"status":"ready"}
//   action=query&code=123456
//       Technician polls.  Before register:            -> {"status":"waiting"}
//                          After register:              -> {"status":"ready","host":"...","port":14532}
//   action=delete&code=123456
//       Technician removes the one-shot record.         -> {"status":"deleted"}
//
// Every response is JSON.
// -----------------------------------------------------------------------------

header('Content-Type: application/json; charset=utf-8');
header('Cache-Control: no-store, no-cache, must-revalidate');

$DATA_DIR = __DIR__ . '/data';
$TTL      = 600; // record lifetime in seconds (10 minutes)

if (!is_dir($DATA_DIR)) {
    @mkdir($DATA_DIR, 0777, true);
}

function json_out($arr) {
    echo json_encode($arr);
    exit;
}

function code_path($dir, $code) {
    return $dir . '/rm_' . $code . '.json';
}

function valid_code($code) {
    return preg_match('/^[0-9]{6}$/', $code) === 1;
}

// Best-effort removal of expired / malformed records.
function cleanup($dir, $ttl) {
    $files = glob($dir . '/rm_*.json');
    if (!$files) {
        return;
    }
    $now = time();
    for ($i = 0; $i < count($files); $i++) {
        $rec = json_decode(@file_get_contents($files[$i]), true);
        if (!is_array($rec) || !isset($rec['ts']) || ($now - (int)$rec['ts']) > $ttl) {
            @unlink($files[$i]);
        }
    }
}

$action = isset($_REQUEST['action']) ? $_REQUEST['action'] : '';
$code   = isset($_REQUEST['code'])   ? $_REQUEST['code']   : '';

cleanup($DATA_DIR, $TTL);

if (!valid_code($code)) {
    json_out(array('status' => 'error', 'message' => 'invalid code'));
}

$path = code_path($DATA_DIR, $code);

if ($action === 'issue') {
    $rec = array('status' => 'waiting', 'ts' => time());
    @file_put_contents($path, json_encode($rec));
    json_out(array('status' => 'waiting'));
}
else if ($action === 'register') {
    $host = isset($_REQUEST['host']) ? $_REQUEST['host'] : '';
    $port = isset($_REQUEST['port']) ? (int)$_REQUEST['port'] : 0;
    if ($host === '' || $port <= 0) {
        json_out(array('status' => 'error', 'message' => 'missing host/port'));
    }
    // Register even if the issue record is gone (host may register first).
    $rec = array('status' => 'ready', 'host' => $host, 'port' => $port, 'ts' => time());
    @file_put_contents($path, json_encode($rec));
    json_out(array('status' => 'ready'));
}
else if ($action === 'query') {
    if (!is_file($path)) {
        json_out(array('status' => 'waiting'));
    }
    $rec = json_decode(@file_get_contents($path), true);
    if (!is_array($rec)) {
        json_out(array('status' => 'waiting'));
    }
    if (isset($rec['status']) && $rec['status'] === 'ready') {
        json_out(array(
            'status' => 'ready',
            'host'   => isset($rec['host']) ? $rec['host'] : '',
            'port'   => isset($rec['port']) ? (int)$rec['port'] : 0
        ));
    }
    json_out(array('status' => 'waiting'));
}
else if ($action === 'delete') {
    @unlink($path);
    json_out(array('status' => 'deleted'));
}
else {
    json_out(array('status' => 'error', 'message' => 'unknown action'));
}
?>
