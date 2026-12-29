local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 3.9
MapInfo.Camera.Z0 = -12.2
MapInfo.Camera.X1 = 12.2
MapInfo.Camera.Z1 = -3.9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.8,
  Y0 = 0,
  Z0 = -12,
  X1 = 3.6,
  Y1 = 2,
  Z1 = -4,
  Action = 0,
  MapType = 15,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4,
  Y0 = 0,
  Z0 = -3.8,
  X1 = 12,
  Y1 = 2,
  Z1 = -3.6,
  Action = 0,
  MapType = 15,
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
  X = 7.5164,
  Y = 0.0078,
  Z = 9.5006
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(120) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1502.lbn",
    X = 4.823,
    Y = 0.0078,
    Z = -8.8
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 9.1245,
  Y = 0.0078,
  Z = -6.2314
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.1965,
  Y = 0.0078,
  Z = -8.3779
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.1287,
  Y = 0.0078,
  Z = -9.6938
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.5601,
  Y = 0.5078,
  Z = -7.0298
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 23}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 37}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(6)
