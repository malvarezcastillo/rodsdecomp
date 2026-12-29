local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 1000
local1 = 0
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -0.95,
  Y = 0.0078,
  Z = 0.8256,
  Radius = 0.2,
  Action = 1,
  MapType = 90,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -0.69,
  Y = 0.0078,
  Z = 0.32
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 85,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub04/sub_0110a.lbn",
  X = 0.202148,
  Y = 0.007812,
  Z = 0.107178,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
