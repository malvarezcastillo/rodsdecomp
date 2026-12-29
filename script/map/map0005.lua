local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 5
MapInfo.Camera.Z0 = -5
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.8,
  Y0 = -2,
  Z0 = -5,
  X1 = 4.6,
  Y1 = 2,
  Z1 = 5,
  Action = 0,
  MapType = 0,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = -2,
  Z0 = -5.2,
  X1 = 15,
  Y1 = 2,
  Z1 = -5.4,
  Action = 0,
  MapType = 0,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = -2,
  Z0 = 5.2,
  X1 = 15,
  Y1 = 2,
  Z1 = 5.4,
  Action = 0,
  MapType = 0,
  MapNo = 8,
  PosNo = -1
}
MapInfo.AreaNum = local1
if GetGameProgress() == 300 then
  local1 = 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 54,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/evt_0301.lbn",
    X = 9.18,
    Y = 1.0078,
    Z = 3.7,
    Rot = 1
  }
  MapInfo.FixNpcInfoNum = local1
end
local1 = 1
MapInfo.Pos[local1] = {
  X = -9.318115,
  Y = 1.507812,
  Z = -6.51001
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
MapInfo.PosNum = local1
SetFieldBgmNo(2)
