// StickCode multi-core batch example (Android / Java).
// Encrypts independent messages in parallel; results stay in input order.
// Pass singleWorker = true to turn parallelism off.
import com.stickcode.core.BatchOptions;
import com.stickcode.core.BatchResult;
import com.stickcode.core.StickCode;
import com.stickcode.core.StickCodeException;
import com.stickcode.core.StickKey;
import java.security.SecureRandom;
import java.util.Arrays;
import java.util.List;

public final class BatchExample {
    public static void run(boolean singleWorker) throws StickCodeException {
        byte[] secret = new byte[32], keyId = new byte[16];
        new SecureRandom().nextBytes(secret);
        try (StickKey key = StickKey.create(secret, keyId)) {
            byte[][] messages = new byte[8][1000];
            for (int i = 0; i < messages.length; i++) Arrays.fill(messages[i], (byte) ('a' + i));

            // Automatic worker selection by default; BatchOptions(true, ...) forces one worker.
            BatchOptions options = singleWorker ? new BatchOptions(true, 8L * 1024 * 1024) : new BatchOptions();
            List<BatchResult> results = key.encryptBatch(messages, null, StickCode.FLAG_COMPRESS,
                                                         StickCode.QUALITY_DEFAULT, null, options);
            for (int i = 0; i < results.size(); i++) {
                BatchResult r = results.get(i);
                if (r.status == StickCode.OK) {
                    boolean same = Arrays.equals(key.decrypt(r.output, null), messages[i]);
                    System.out.println("#" + i + " ok " + messages[i].length + " -> " + r.output.length
                            + " bytes, round-trip " + (same ? "OK" : "FAILED"));
                } else {
                    System.out.println("#" + i + " failed: status " + r.status);
                }
            }
        } finally {
            StickCode.wipe(secret);
        }
    }
}
