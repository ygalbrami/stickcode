# Optional Keychain key vault for StickCode (this-device-only, non-synchronizable). Generated with the release assets.
Pod::Spec.new do |s|
  s.name                  = 'StickCodeKeychain'
  s.version               = '6.2.1'
  s.summary               = 'Keychain-backed key vault for the StickCode iOS SDK.'
  s.homepage              = 'https://github.com/ygalbrami/stickcode'
  s.license               = { :type => 'Proprietary', :file => 'LICENSE.md' }
  s.authors               = 'Ygal Brami'
  s.source                = { :http => 'https://github.com/ygalbrami/stickcode/releases/download/v6.2.1/StickCode-ios-6.2.1.zip', :sha256 => '7956c32f707c464f387accdd39b4441876ca4598237b05731ba31f987297a6b1' }
  s.platform              = :ios, '13.0'
  s.swift_versions        = ['5.5', '5.9', '6.0']
  s.static_framework      = true
  s.dependency            'StickCode', '6.2.1'
  s.vendored_frameworks   = 'StickCodeKeychain.xcframework'
  s.frameworks            = 'Security'
end
