if (voiceActive) {
    voiceService.unregisterRemotes();
    recordTimer.stop();
    speakerOutput = 0;
    if (voiceState() > VoiceRestricted)
        voiceService.setMode(onlinePort, idleVoiceMode);
}
voiceService.stop();
voiceActive = 0;
