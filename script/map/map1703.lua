local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -11.2
MapInfo.Camera.Z0 = -3.2
MapInfo.Camera.X1 = -2.8
MapInfo.Camera.Z1 = 3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = -3.1,
  X1 = 0,
  Y1 = 2,
  Z1 = -3.2,
  Action = 0,
  MapType = 17,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = 3.1,
  X1 = 0,
  Y1 = 2,
  Z1 = 3.2,
  Action = 0,
  MapType = 17,
  MapNo = 6,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(165) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1703.lbn",
    X = -6.6924,
    Y = 0.5078,
    Z = -0.3101
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -9.3013,
  Y = 0.0078,
  Z = -0.9604
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 24}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 45}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 5
SetFieldBgmNo(6)
