local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 3.95
MapInfo.Camera.Z0 = -10
MapInfo.Camera.X1 = 10
MapInfo.Camera.Z1 = -3.7
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.9,
  Y0 = -2,
  Z0 = -7,
  X1 = 3.6999999999999997,
  Y1 = 4,
  Z1 = -5,
  Action = 0,
  MapType = 31,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 7,
  Y0 = -2,
  Z0 = -3.6,
  X1 = 9,
  Y1 = 4,
  Z1 = -3.4,
  Action = 0,
  MapType = 31,
  MapNo = 5,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(184) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre3102.lbn",
    X = 9.251,
    Y = 0.0078,
    Z = -9.2749
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 8.8584,
  Y = 0.0078,
  Z = -7.1279
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.0847,
  Y = 0.0078,
  Z = -9.1582
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 22}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 48}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(7)
