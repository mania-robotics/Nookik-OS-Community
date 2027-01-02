// SPDX-License-Identifier: MPL-2.0
import Foundation
import AVFoundation
let text = String(decoding: FileHandle.standardInput.readDataToEndOfFile(), as: UTF8.self)
let speech = AVSpeechSynthesizer()
let phrase = AVSpeechUtterance(string: text)
phrase.voice = AVSpeechSynthesisVoice(language: CommandLine.arguments.last ?? "de-DE")
phrase.rate = 0.49
var samples = [Float]()
var rate = 0.0
speech.write(phrase) { buffer in
    guard let b = buffer as? AVAudioPCMBuffer else {exit(1)}
    if b.frameLength == 0 {
        guard samples.count > 500, rate > 0 else {exit(2)}
        var pcm = [Int16]()
        for i in 0..<min(320000, Int(Double(samples.count-1)*16000/rate)) {
            let pos = Double(i)*rate/16000
            let j = Int(pos)
            let v = samples[j] + Float(pos-Double(j))*(samples[j+1]-samples[j])
            pcm.append(Int16(clamping:Int(v*31000)))
        }
        pcm.withUnsafeBytes { FileHandle.standardOutput.write(Data($0)) }
        exit(0)
    }
    rate = b.format.sampleRate
    if let src=b.floatChannelData { samples.append(contentsOf:UnsafeBufferPointer(start:src[0],count:Int(b.frameLength))) }
    else if let src=b.int16ChannelData { for j in 0..<Int(b.frameLength) {samples.append(Float(src[0][j])/32768)} }
}
RunLoop.current.run(until: Date().addingTimeInterval(16))
exit(3)
