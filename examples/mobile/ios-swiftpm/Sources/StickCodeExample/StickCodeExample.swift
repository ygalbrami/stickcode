import Foundation
import Security
import StickCode
import StickCodeKeychain

/// Runs the whole example and returns human-readable result lines.
/// It never returns or prints key material, key ids, plaintext or ciphertext bytes.
public func runStickCodeExample() throws -> [String] {
    var log: [String] = []

    // 1. Keys: 32 secret bytes + a 16-byte PUBLIC key id, both from the system CSPRNG.
    func random(_ count: Int) throws -> Data {
        var bytes = Data(count: count)
        let status = bytes.withUnsafeMutableBytes { SecRandomCopyBytes(kSecRandomDefault, count, $0.baseAddress!) }
        guard status == errSecSuccess else { throw StickCodeError(code: StickCodeError.rngFailed) }
        return bytes
    }
    let keyId = try random(16)
    let key = try StickKey(key: try random(32), keyId: keyId)
    log.append("core: ABI \(StickCode.abiVersion), \(StickCode.version)")
    try StickCode.selfTest()

    // 2. Encrypt + decrypt. `aad` is authenticated but not encrypted (it must match on decrypt).
    //    flagCompress enables Brotli; quality is 0...11 (StickCode.qualityDefault = 5).
    let message = Data("שלום 🌍 hello from StickCode".utf8)
    let context = Data("example-v1".utf8)
    let blob = try key.encrypt(message, aad: context, flags: StickCode.flagCompress, quality: 5)
    let back = try key.decrypt(blob, aad: context)
    log.append("round trip: \(back == message ? "OK" : "MISMATCH")")

    // 3. The public key id can be read from a blob WITHOUT the key (untrusted until decrypt succeeds).
    log.append("key id readable: \(try StickCode.peekKeyId(blob) == keyId)")

    // 4. Wrong key -> StickCodeError.authFailed and no output.
    let otherKey = try StickKey(key: try random(32), keyId: keyId)
    do { _ = try otherKey.decrypt(blob, aad: context); log.append("wrong key: UNEXPECTEDLY ACCEPTED") }
    catch let error as StickCodeError where error.code == StickCodeError.authFailed { log.append("wrong key: rejected (authFailed)") }

    // 5. Corrupted or truncated data is rejected the same way (never partially decrypted).
    var damaged = blob; damaged[damaged.count - 1] ^= 0x01
    do { _ = try key.decrypt(damaged, aad: context); log.append("corrupted: UNEXPECTEDLY ACCEPTED") }
    catch let error as StickCodeError { log.append("corrupted: rejected (\(error.code))") }
    do { _ = try key.decrypt(blob.prefix(10), aad: context); log.append("truncated: UNEXPECTEDLY ACCEPTED") }
    catch let error as StickCodeError { log.append("truncated: rejected (\(error.code))") }

    // 6. Keychain key vault: the library generates the key (SecRandomCopyBytes) and stores it as
    //    kSecAttrAccessibleWhenUnlockedThisDeviceOnly, non-synchronizable. The key never leaves the vault;
    //    you work with it inside `withKey`. Requires the app's keychain entitlement (a real, signed app).
    let vault = try KeychainKeyVault(namespace: "com.example.stickcode-demo")
    let vaultKeyId = try random(16)
    _ = try vault.delete(keyId: vaultKeyId)
    try vault.createKey(keyId: vaultKeyId)
    let vaultRoundTrip: Bool = try vault.withKey(keyId: vaultKeyId) { storedKey in
        try storedKey.decrypt(try storedKey.encrypt(message)) == message
    }
    log.append("keychain-generated key round trip: \(vaultRoundTrip ? "OK" : "MISMATCH")")
    _ = try vault.delete(keyId: vaultKeyId)
    log.append("keychain key deleted: \(!(try vault.exists(keyId: vaultKeyId)))")
    return log
}
