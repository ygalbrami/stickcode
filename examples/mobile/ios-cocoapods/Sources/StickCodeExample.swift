import Foundation
import Security
import StickCode
import StickCodeKeychain   // only if you added the optional StickCodeKeychain pod

/// Minimal Swift usage. Returns result lines; never returns or prints keys, key ids or plaintext.
public func runStickCodeCocoaPodsExample() throws -> [String] {
    func random(_ n: Int) throws -> Data {
        var d = Data(count: n)
        guard d.withUnsafeMutableBytes({ SecRandomCopyBytes(kSecRandomDefault, n, $0.baseAddress!) }) == errSecSuccess
        else { throw StickCodeError(code: StickCodeError.rngFailed) }
        return d
    }
    var log: [String] = []
    let keyId = try random(16)                                   // public identifier, not secret
    let key = try StickKey(key: try random(32), keyId: keyId)    // 32 secret bytes

    let message = Data("hello from CocoaPods".utf8)
    let blob = try key.encrypt(message, flags: StickCode.flagCompress, quality: 5)
    log.append("round trip: \(try key.decrypt(blob) == message ? "OK" : "MISMATCH")")

    let wrong = try StickKey(key: try random(32), keyId: keyId)
    do { _ = try wrong.decrypt(blob) } catch let e as StickCodeError { log.append("wrong key: rejected (\(e.code == StickCodeError.authFailed ? "authFailed" : String(e.code)))") }

    var damaged = blob; damaged[damaged.count / 2] ^= 0xFF
    do { _ = try key.decrypt(damaged) } catch let e as StickCodeError { log.append("corrupted: rejected (\(e.code))") }

    // Optional Keychain vault (needs a signed app with a keychain entitlement):
    // let vault = try KeychainKeyVault(namespace: "com.example.app"); try vault.createKey(keyId: id)
    // try vault.withKey(keyId: id) { k in try k.encrypt(message) }
    return log
}
