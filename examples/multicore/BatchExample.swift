// StickCode multi-core batch example (iOS / Swift).
// Encrypts independent messages in parallel; results stay in input order.
// Pass singleWorker: true to turn parallelism off.
import Foundation
import StickCode

func runBatchExample(singleWorker: Bool) async throws {
    var secret = Data((0..<32).map { _ in UInt8.random(in: 0...255) })
    defer { StickCode.wipe(&secret) }
    let key = try StickKey(key: secret, keyId: Data(count: 16))

    let messages = (0..<8).map { Data(repeating: UInt8(ascii: "a") + UInt8($0), count: 1000) }

    // Automatic worker selection by default; singleWorker: true forces one worker.
    let options = StickBatchOptions(singleWorker: singleWorker)
    let results = await key.encryptBatch(messages, flags: StickCode.flagCompress, options: options)

    for (i, r) in results.enumerated() {
        if r.status == 0, let blob = r.output {
            let same = try key.decrypt(blob) == messages[i]
            print("#\(i) ok \(messages[i].count) -> \(blob.count) bytes, round-trip \(same ? "OK" : "FAILED")")
        } else {
            print("#\(i) failed: \(r.error.map { "\($0)" } ?? "status \(r.status)")")
        }
    }
}
