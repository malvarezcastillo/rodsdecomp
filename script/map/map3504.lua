local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -12.5
MapInfo.Camera.Z0 = -1.5
MapInfo.Camera.X1 = -4
MapInfo.Camera.Z1 = 6.2
local1 = 0
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7,
  Y0 = -2.5,
  Z0 = 6.4,
  X1 = -9,
  Y1 = 2,
  Z1 = 6.2,
  Action = 0,
  MapType = 35,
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
  X = 2.6,
  Y = 0.0078,
  Z = -10.5
}
MapInfo.PosNum = local1
local local2 = GetRand(0, 7)
local1 = 0
if GetGameProgress() >= 411 and local2 < 7 then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 25,
    Size = 2,
    Attr = 1,
    ScriptName = "",
    X = -8,
    Y = 0.0078,
    Z = 1.8
  }
elseif GetGameProgress() >= 411 and local2 == 7 then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 76,
    Size = 2,
    Attr = 1,
    ScriptName = "",
    X = -8,
    Y = 0.0078,
    Z = 1.8
  }
end
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 104 then
  RegistFieldStartScript("/script/event/evt_0108.lbn")
end
SetFieldBgmNo(4)
