# Optional Keychain key vault for StickCode (this-device-only, non-synchronizable). Generated with the release assets.
Pod::Spec.new do |s|
  s.name                  = 'StickCodeKeychain'
  s.version               = '6.3.0'
  s.summary               = 'Keychain-backed key vault for the StickCode iOS SDK.'
  s.homepage              = 'https://github.com/ygalbrami/stickcode'
  s.license               = { :type => 'Proprietary', :file => 'LICENSE.md' }
  s.authors               = 'Ygal Brami'
  s.source                = { :http => 'https://github.com/ygalbrami/stickcode/releases/download/v6.3.0/StickCode-ios-6.3.0.zip', :sha256 => 'bf9c4823e8d290ff64976ededa07306071435d2a21c8c568d6bfe31237ab4d6d' }
  s.platform              = :ios, '13.0'
  s.swift_versions        = ['5.5', '5.9', '6.0']
  s.static_framework      = true
  s.dependency            'StickCode', '6.3.0'
  s.vendored_frameworks   = 'StickCodeKeychain.xcframework'
  s.frameworks            = 'Security'
end
