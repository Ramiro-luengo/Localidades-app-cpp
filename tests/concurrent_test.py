#!/usr/bin/env python3
import asyncio
import aiohttp
import time
from datetime import datetime

async def make_request(session, url, request_id):
    start_time = time.time()
    try:
        async with session.get(url) as response:
            text = await response.text()
            elapsed = time.time() - start_time
            status = response.status
            print(f"[{datetime.now().strftime('%H:%M:%S.%f')}] Request {request_id:2d}: Status={status}, Time={elapsed:.3f}s")
            return status
    except Exception as e:
        elapsed = time.time() - start_time
        print(f"[{datetime.now().strftime('%H:%M:%S.%f')}] Request {request_id:2d}: Error={str(e)}, Time={elapsed:.3f}s")
        return None

async def main():
    url = "http://localhost:8080"  # ajusta al puerto que uses
    num_requests = 10
    
    print(f"\nIniciando {num_requests} peticiones concurrentes a {url}")
    print("-" * 60)
    
    async with aiohttp.ClientSession() as session:
        tasks = [make_request(session, url, i+1) for i in range(num_requests)]
        start_time = time.time()
        results = await asyncio.gather(*tasks)
        total_time = time.time() - start_time
    
    print("-" * 60)
    success = len([r for r in results if r == 200])
    failed = len([r for r in results if r and r != 200])
    errors = len([r for r in results if r is None])
    
    print(f"\nResumen:")
    print(f"- Exitosas (200 OK):  {success}")
    print(f"- Fallidas (no 200):  {failed}")
    print(f"- Errores conexión:   {errors}")
    print(f"- Tiempo total:       {total_time:.2f}s")

if __name__ == "__main__":
    asyncio.run(main())